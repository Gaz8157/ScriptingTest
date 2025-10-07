
class GAZ_ElevatorComponentClass : ScriptComponentClass {}

[ComponentEditorProps(category: "GameScripted/GAZ/Elevator", description: "Networked elevator controller")]
class GAZ_ElevatorComponent : ScriptComponent
{
	// ---------------- Editor attributes ----------------
	[Attribute(defvalue: "0 0 0", desc: "Local base position of the cab. Offsets are added to this.")]
	vector m_vBaseLocal;

	[Attribute(desc: "Per-floor local offsets added to BaseLocal. Index is floor number (0..N-1).", category: "Floors")]
	ref array<vector> m_aFloorOffsets;

	[Attribute(defvalue: "1.25", uiwidget: UIWidgets.Slider, params: "0.1 10 0.05", desc: "Seconds to move one floor at default distance", category: "Motion")]
	float m_fSecondsPerFloor = 1.25;

	[Attribute(defvalue: "2.0", uiwidget: UIWidgets.Slider, params: "1 5 0.25", desc: "Ease in/out exponent (1=linear, 2=quadratic...)", category: "Motion")]
	float m_fEasePower = 2.0;

	[Attribute(defvalue: "true", desc: "Block motion while any doors are open (hook is stubbed for now)", category: "Doors")]
	bool m_bDoorInterlock = true;

	[Attribute(defvalue: "0.75", uiwidget: UIWidgets.Slider, params: "0 3 0.05", desc: "Max seconds to wait for doors to close before moving", category: "Doors")]
	float m_fDoorWaitMaxCfg = 0.75;

	[Attribute(defvalue: "0.2", uiwidget: UIWidgets.Slider, params: "0 2 0.05", desc: "Spam guard between requests (server)", category: "Net")]
	float m_fRequestCooldown = 0.2;

	// ---------------- Runtime (authoritative on server) ----------------
	protected RplComponent m_Rpl;
	protected IEntity m_Owner;

	protected int   m_iCurrentFloor = 0;
	protected int   m_iTargetFloor  = 0;
	protected bool  m_bMoving       = false;

	protected float m_fMoveT        = 0.0;   // 0..1 blend during move
	protected vector m_vStartLocal, m_vEndLocal;

	protected float m_fCooldown     = 0.0;
	protected float m_fDoorWaitLeft = 0.0;

	protected vector m_vCurrentLocal; // track local so we don’t need inverse transforms
	protected ref array<int> m_CallQueue = {};

	// ------------- Lifecycle -------------
	override void OnPostInit(IEntity owner)
	{
		m_Owner = owner;
		m_Rpl   = RplComponent.Cast(owner.FindComponent(RplComponent));
		
		// Initialize floor offsets like VAPE - create defaults if none exist
		if (!m_aFloorOffsets) m_aFloorOffsets = new array<vector>();
		if (m_aFloorOffsets.Count() == 0)
		{
			Print("[GAZ_Elevator] No floor offsets configured, creating defaults");
			m_aFloorOffsets.Insert("0 0 0");  // Ground floor
			m_aFloorOffsets.Insert("0 3 0");  // Floor 1 - 3 meters up
		}

		// Store current transform as base (like VAPE does)
		vector baseTm[4];
		owner.GetTransform(baseTm);
		m_vBaseLocal = baseTm[3]; // Use current position as base local
		
		// Debug: Log initial setup
		vector initialPos = owner.GetOrigin();
		Print(string.Format("[GAZ_Elevator] Initial position: %1", initialPos.ToString()));
		Print(string.Format("[GAZ_Elevator] Base local set to: %1", m_vBaseLocal.ToString()));
		Print(string.Format("[GAZ_Elevator] Floor count: %1", m_aFloorOffsets.Count()));
		
		// Initialize current position WITHOUT moving the entity
		m_vCurrentLocal = m_vBaseLocal + m_aFloorOffsets[m_iCurrentFloor];
		m_iTargetFloor = m_iCurrentFloor;
		m_bMoving = false;
		m_fMoveT = 0;
		
		Print(string.Format("[GAZ_Elevator] Initialized at floor %1, staying at current position", m_iCurrentFloor));

		// Enable EOnFrame
		SetEventMask(owner, EntityEvent.FRAME);
	}

	// NOTE: param name must be exactly 'timeSlice'
	override void EOnFrame(IEntity owner, float timeSlice)
	{
		// Server drives; clients follow via replication
		if (!Replication.IsServer())
			return;

		// Cooldown tick
		if (m_fCooldown > 0) m_fCooldown = Math.Max(m_fCooldown - timeSlice, 0);

		if (!m_bMoving)
		{
			// Drain queue
			if (m_CallQueue.Count() > 0)
			{
				int next = m_CallQueue[0];
				m_CallQueue.RemoveOrdered(0);
				StartMoveTo(next);
			}
			return;
		}

		// Door interlock at departure
		if (m_bDoorInterlock && m_fMoveT == 0)
		{
			if (!DoorsClosedAtCurrentFloor())
			{
				m_fDoorWaitLeft -= timeSlice;
				if (m_fDoorWaitLeft > 0)
					return; // wait for doors
				// timed out → proceed anyway
			}
		}

		// Advance blend
		float dur = ComputeMoveDuration(m_vStartLocal, m_vEndLocal);
		if (dur <= 0) dur = 0.001;

		m_fMoveT = Math.Clamp(m_fMoveT + (timeSlice / dur), 0, 1);

		float t = EaseInOut(m_fMoveT, m_fEasePower);
		vector L = m_vStartLocal * (1.0 - t) + m_vEndLocal * t; // vector lerp

		SetOwnerLocalPosition(L);
		m_vCurrentLocal = L;

		if (m_fMoveT >= 1.0)
		{
			FinishArrive();
		}
	}

	// ------------- Public API (panels & scripts call these) -------------
	void RequestGotoFloor(int floorIndex)
	{
		Print(string.Format("[GAZ_Elevator] RequestGotoFloor called: floor %1, isServer: %2", floorIndex, Replication.IsServer()));
		
		if (Replication.IsServer())
			SV_RequestGoto(floorIndex);
		else
			RPC_SV_RequestGoto(floorIndex);
	}

	void RequestCall(int floorIndex, float minDelay = 0.15)
	{
		if (Replication.IsServer())
			SV_RequestCall(floorIndex, minDelay);
		else
			RPC_SV_RequestCall(floorIndex, minDelay);
	}

	// Toggle between floor 0 and 1 (for compatibility with bollard control)
	void RequestToggle()
	{
		int currentFloor = GetCurrentFloor();
		int targetFloor;
		if (currentFloor == 0)
			targetFloor = 1;
		else
			targetFloor = 0;
		RequestGotoFloor(targetFloor);
	}

	int GetCurrentFloor()  { return m_iCurrentFloor; }
	int GetTargetFloor()   { return m_iTargetFloor;  }
	bool IsMoving()        { return m_bMoving;       }
	int GetFloorCount()    { return m_aFloorOffsets.Count(); }

	// ------------- Server authority -------------
	protected void SV_RequestGoto(int floorIndex)
	{
		Print(string.Format("[GAZ_Elevator] SV_RequestGoto: floor %1, current %2, moving %3", floorIndex, m_iCurrentFloor, m_bMoving));
		
		if (!ValidateFloor(floorIndex)) 
		{
			Print(string.Format("[GAZ_Elevator] Invalid floor %1, max floors: %2", floorIndex, m_aFloorOffsets.Count()));
			return;
		}
		
		if (m_fCooldown > 0) 
		{
			Print(string.Format("[GAZ_Elevator] Request blocked by cooldown: %1s remaining", m_fCooldown));
			return;
		}

		m_fCooldown = m_fRequestCooldown;

		if (!m_bMoving && m_iCurrentFloor == floorIndex) 
		{
			Print("[GAZ_Elevator] Already at target floor, ignoring request");
			return;
		}

		Print("[GAZ_Elevator] Starting movement...");
		m_CallQueue.Clear();
		StartMoveTo(floorIndex);
	}

	protected void SV_RequestCall(int floorIndex, float minDelay)
	{
		if (!ValidateFloor(floorIndex)) return;
		if (m_fCooldown > 0) return;

		m_fCooldown = Math.Max(m_fRequestCooldown, minDelay);

		if (m_bMoving && m_iTargetFloor == floorIndex) return;
		if (!m_bMoving && m_iCurrentFloor == floorIndex) return;

		if (m_CallQueue.Find(floorIndex) == -1)
			m_CallQueue.Insert(floorIndex);
	}

	// ------------- Movement core -------------
	protected void StartMoveTo(int floorIndex)
	{
		Print(string.Format("[GAZ_Elevator] StartMoveTo: floor %1", floorIndex));
		
		m_iTargetFloor  = floorIndex;
		m_bMoving       = true;
		m_fMoveT        = 0.0;
		m_fDoorWaitLeft = m_fDoorWaitMaxCfg;

		m_vStartLocal   = m_vCurrentLocal;
		m_vEndLocal     = ComputeFloorLocal(floorIndex);
		
		Print(string.Format("[GAZ_Elevator] Movement setup: start %1 -> end %2", m_vStartLocal.ToString(), m_vEndLocal.ToString()));
		
		float duration = ComputeMoveDuration(m_vStartLocal, m_vEndLocal);
		Print(string.Format("[GAZ_Elevator] Movement duration: %1 seconds", duration));

		// Nudge replication
		if (m_Rpl)
			m_Rpl.ForceNodeMovement(m_Owner.GetOrigin());
	}

	protected void FinishArrive()
	{
		m_bMoving       = false;
		m_vCurrentLocal = m_vEndLocal;
		SetOwnerLocalPosition(m_vCurrentLocal);

		m_iCurrentFloor = m_iTargetFloor;

		// TODO: arrival ding / open doors hook
	}

	// ------------- Helpers -------------
	protected bool ValidateFloor(int idx)
	{
		return idx >= 0 && idx < m_aFloorOffsets.Count();
	}

	protected bool ValidateConfiguration()
	{
		if (!m_aFloorOffsets || m_aFloorOffsets.Count() == 0)
		{
			Print("[GAZ_Elevator] Warning: No floor offsets configured. Component will not move entity.");
			return false;
		}
		
		Print(string.Format("[GAZ_Elevator] Configuration valid: %1 floors configured", m_aFloorOffsets.Count()));
		for (int i = 0; i < m_aFloorOffsets.Count(); i++)
		{
			Print(string.Format("[GAZ_Elevator] Floor %1 offset: %2", i, m_aFloorOffsets[i].ToString()));
		}
		return true;
	}

	protected vector ComputeFloorLocal(int idx)
	{
		if (!ValidateFloor(idx)) return m_vBaseLocal;
		return m_vBaseLocal + m_aFloorOffsets[idx];
	}

	protected float ComputeMoveDuration(vector a, vector b)
	{
		float dist = vector.Distance(a, b);
		float unit = 3.0; // meters per floor (tune)
		return Math.Max(0.05, m_fSecondsPerFloor * (dist / unit));
	}

	protected float EaseInOut(float t, float p)
	{
		if (t <= 0) return 0;
		if (t >= 1) return 1;
		float k = 0.5;
		if (t < k) return 0.5 * Math.Pow(2.0 * t, p);
		return 1.0 - 0.5 * Math.Pow(2.0 * (1.0 - t), p);
	}

	protected bool DoorsClosedAtCurrentFloor()
	{
		// Stub: return true for now. We’ll wire real door checks next.
		return true;
	}

	protected void SetOwnerLocalPosition(vector localPos)
	{
		if (!m_Owner)
		{
			Print("[GAZ_Elevator] Error: Owner is null in SetOwnerLocalPosition");
			return;
		}

		// Debug: Log position change
		vector oldPos = m_Owner.GetOrigin();
		Print(string.Format("[GAZ_Elevator] Moving from %1 to local %2", oldPos.ToString(), localPos.ToString()));

		// Create transform matrix with new position (like VAPE does)
		vector tm[4];
		m_Owner.GetTransform(tm);
		tm[3] = localPos; // Set the position component
		
		// Store previous world position for replication
		vector prevWorldPos = m_Owner.GetOrigin();
		
		// Set the new transform
		m_Owner.SetTransform(tm);

		// Debug: Log final position
		vector newPos = m_Owner.GetOrigin();
		Print(string.Format("[GAZ_Elevator] Final position: %1", newPos.ToString()));

		// Force replication update (like VAPE does)
		if (m_Rpl)
			m_Rpl.ForceNodeMovement(prevWorldPos);
	}

	protected void SetLocalToFloorImmediate(int floorIndex)
	{
		m_vCurrentLocal = ComputeFloorLocal(floorIndex);
		SetOwnerLocalPosition(m_vCurrentLocal);
		m_iCurrentFloor = floorIndex;
		m_iTargetFloor  = floorIndex;
		m_bMoving       = false;
		m_fMoveT        = 0;
	}

	// ------------- RPC (client → server) -------------
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void RPC_SV_RequestGoto(int floorIndex)
	{
		Print(string.Format("[GAZ_Elevator] RPC_SV_RequestGoto received: floor %1, isServer: %2", floorIndex, Replication.IsServer()));
		
		if (!Replication.IsServer()) 
		{
			Print("[GAZ_Elevator] RPC received on client, ignoring");
			return;
		}
		
		SV_RequestGoto(floorIndex);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void RPC_SV_RequestCall(int floorIndex, float minDelay)
	{
		if (!Replication.IsServer()) return;
		SV_RequestCall(floorIndex, minDelay);
	}
}
