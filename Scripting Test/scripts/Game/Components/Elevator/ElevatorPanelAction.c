class GAZ_ElevatorPanelAction : SCR_ScriptedUserAction
{
	[Attribute(defvalue: "0", uiwidget: UIWidgets.Slider, params: "0 64 1",
		desc: "Floor index to go to (0..N-1).")]
	int m_TargetFloor;

	[Attribute(defvalue: "false", desc: "Use hall-call queue instead of immediate goto")]
	bool m_bUseCall;

	[Attribute(defvalue: "0.15", uiwidget: UIWidgets.Slider, params: "0 2 0.05",
		desc: "Minimum delay (seconds) between queued calls (server-side anti-spam)")]
	float m_fMinCallDelay;

	// Cached from last CanBeShownScript call (per viewing player; OK for now)
	protected bool m_bLastGateAllowed = true;

	// ---------------- UI ----------------
	override bool GetActionNameScript(out string outName)
	{
		// Get elevator info for better action name (like VAPE does)
		IEntity owner = GetOwner();
		GAZ_ElevatorComponent elev = null;
		if (owner) elev = FindElevator(owner);
		
		if (elev)
		{
			int currentFloor = elev.GetCurrentFloor();
			bool isMoving = elev.IsMoving();
			
			if (isMoving)
			{
				outName = string.Format("Elevator: Moving... (Floor %1)", m_TargetFloor);
			}
			else if (currentFloor == m_TargetFloor)
			{
				outName = string.Format("Elevator: Already at Floor %1", m_TargetFloor);
			}
			else
			{
				outName = string.Format("Elevator: Go to Floor %1", m_TargetFloor);
			}
		}
		else
		{
			outName = string.Format("Elevator: Go to Floor %1 [NO ELEVATOR]", m_TargetFloor);
		}
		
		if (!m_bLastGateAllowed)
			outName += " [LOCKED]";
			
		return true;
	}

	override bool CanBeShownScript(IEntity user)
	{
		Print("[GAZ_PanelAction] CanBeShownScript called");
		
		IEntity owner = GetOwner();
		if (!owner) 
		{
			Print("[GAZ_PanelAction] No owner entity found");
			return false;
		}
		
		Print(string.Format("[GAZ_PanelAction] Owner: %1", owner.GetName()));

		GAZ_ElevatorComponent elev = FindElevator(owner);
		if (!elev) 
		{
			Print("[GAZ_PanelAction] No elevator component found");
			return false;
		}
		
		Print("[GAZ_PanelAction] Elevator component found");

		int n = elev.GetFloorCount();
		Print(string.Format("[GAZ_PanelAction] Floor count: %1, target floor: %2", n, m_TargetFloor));
		
		if (m_TargetFloor < 0 || m_TargetFloor >= n)
		{
			Print(string.Format("[GAZ_PanelAction] Invalid target floor %1 (max: %2)", m_TargetFloor, n-1));
			return false;
		}

		// Keycard gate (if a reader exists)
		GAZ_KeycardReaderComponent reader = FindReader(owner);
		if (reader)
		{
			m_bLastGateAllowed = reader.AcceptsUser(user);
			Print(string.Format("[GAZ_PanelAction] Keycard reader found, access allowed: %1", m_bLastGateAllowed));
		}
		else
		{
			m_bLastGateAllowed = true; // no reader → open access
			Print("[GAZ_PanelAction] No keycard reader, access granted");
		}

		Print("[GAZ_PanelAction] Action can be shown");
		// Show even if locked, so players get feedback in the name
		return true;
	}

	override bool CanBePerformedScript(IEntity user)
	{
		Print(string.Format("[GAZ_PanelAction] CanBePerformedScript called, gate allowed: %1", m_bLastGateAllowed));
		
		// Additional validation - make sure elevator is still available and not busy
		IEntity owner = GetOwner();
		if (!owner) 
		{
			Print("[GAZ_PanelAction] No owner in CanBePerformedScript");
			return false;
		}
		
		GAZ_ElevatorComponent elev = FindElevator(owner);
		if (!elev) 
		{
			Print("[GAZ_PanelAction] No elevator found in CanBePerformedScript");
			return false;
		}
		
		// Check if elevator is busy (like VAPE does)
		if (elev.IsMoving())
		{
			Print("[GAZ_PanelAction] Elevator is busy, cannot perform action");
			return false;
		}
		
		// Check if already at target floor
		if (elev.GetCurrentFloor() == m_TargetFloor)
		{
			Print(string.Format("[GAZ_PanelAction] Already at target floor %1", m_TargetFloor));
			return false;
		}
		
		// Only perform if CanBeShown passed the same checks AND gate allows
		return m_bLastGateAllowed;
	}

	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		Print(string.Format("[GAZ_PanelAction] PerformAction called - Target floor: %1, UseCall: %2", m_TargetFloor, m_bUseCall));
		
		if (!pOwnerEntity) 
		{
			Print("[GAZ_PanelAction] No owner entity in PerformAction");
			return;
		}

		GAZ_ElevatorComponent elev = FindElevator(pOwnerEntity);
		if (!elev) 
		{
			Print("[GAZ_PanelAction] No elevator component found in PerformAction");
			return;
		}

		// (Safety) Re-check gate at perform time
		GAZ_KeycardReaderComponent reader = FindReader(pOwnerEntity);
		if (reader && !reader.AcceptsUser(pUserEntity))
		{
			Print("[GAZ_PanelAction] Access denied by keycard reader");
			return;
		}

		Print("[GAZ_PanelAction] Sending elevator request...");
		if (m_bUseCall)
		{
			Print(string.Format("[GAZ_PanelAction] Calling RequestCall(%1, %2)", m_TargetFloor, m_fMinCallDelay));
			elev.RequestCall(m_TargetFloor, m_fMinCallDelay);
		}
		else
		{
			Print(string.Format("[GAZ_PanelAction] Calling RequestGotoFloor(%1)", m_TargetFloor));
			elev.RequestGotoFloor(m_TargetFloor);
		}
	}

	// ---------------- helpers ----------------
	protected GAZ_ElevatorComponent FindElevator(IEntity from)
	{
		Print(string.Format("[GAZ_PanelAction] FindElevator searching from: %1", from.GetName()));
		
		// this entity
		GAZ_ElevatorComponent elev = GAZ_ElevatorComponent.Cast(from.FindComponent(GAZ_ElevatorComponent));
		if (elev) 
		{
			Print("[GAZ_PanelAction] Found elevator on same entity");
			return elev;
		}

		// parents
		IEntity p = from.GetParent();
		int parentLevel = 0;
		while (p)
		{
			parentLevel++;
			Print(string.Format("[GAZ_PanelAction] Checking parent level %1: %2", parentLevel, p.GetName()));
			elev = GAZ_ElevatorComponent.Cast(p.FindComponent(GAZ_ElevatorComponent));
			if (elev) 
			{
				Print(string.Format("[GAZ_PanelAction] Found elevator on parent level %1", parentLevel));
				return elev;
			}
			p = p.GetParent();
		}

		// children (useful if cab is nested)
		IEntity child = from.GetChildren();
		int childCount = 0;
		while (child)
		{
			childCount++;
			Print(string.Format("[GAZ_PanelAction] Checking child %1: %2", childCount, child.GetName()));
			elev = GAZ_ElevatorComponent.Cast(child.FindComponent(GAZ_ElevatorComponent));
			if (elev) 
			{
				Print(string.Format("[GAZ_PanelAction] Found elevator on child %1", childCount));
				return elev;
			}
			child = child.GetSibling();
		}
		
		Print("[GAZ_PanelAction] No elevator component found in hierarchy");
		return null;
	}
	
	// Helper method for finding entities by name (like VAPE has)
	protected IEntity FindEntityByNameGlobal(IEntity context, string name)
	{
		World w = GetGame().GetWorld();
		if (w)
		{
			IEntity eWorld = w.FindEntityByName(name);
			if (eWorld) return eWorld;
		}

		IEntity root = context;
		while (root && root.GetParent()) root = root.GetParent();
		return FindDescendantByName(root, name);
	}

	protected IEntity FindDescendantByName(IEntity root, string name)
	{
		if (!root) return null;
		if (root.GetName() == name) return root;

		IEntity ch = root.GetChildren();
		while (ch)
		{
			IEntity hit = FindDescendantByName(ch, name);
			if (hit) return hit;
			ch = ch.GetSibling();
		}
		return null;
	}

	protected GAZ_KeycardReaderComponent FindReader(IEntity from)
	{
		// this entity
		GAZ_KeycardReaderComponent r = GAZ_KeycardReaderComponent.Cast(from.FindComponent(GAZ_KeycardReaderComponent));
		if (r) return r;

		// parents (most common: reader lives on panel root)
		IEntity p = from.GetParent();
		while (p)
		{
			r = GAZ_KeycardReaderComponent.Cast(p.FindComponent(GAZ_KeycardReaderComponent));
			if (r) return r;
			p = p.GetParent();
		}
		return null;
	}
}