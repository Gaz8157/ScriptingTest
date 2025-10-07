class GAZ_KeycardReaderComponentClass : ScriptComponentClass {}

[ComponentEditorProps(category: "GameScripted/GAZ/Access", description: "Keycard reader that verifies required tags on the user")]
class GAZ_KeycardReaderComponent : ScriptComponent
{
	// Tags the user must present via a GAZ_KeycardComponent
	[Attribute(desc: "Required keycard tags. Leave empty for open access.", category: "Access")]
	ref array<string> m_RequiredTags = {};

	// If true: any one tag matches is enough. If false: require ALL tags.
	[Attribute(defvalue: "true", desc: "Any-tag mode (true) or require all tags (false).", category: "Access")]
	bool m_bAnyTagSatisfies = true;

	// Optional debug logging
	[Attribute(defvalue: "false", desc: "Print accept/deny decisions to log", category: "Debug")]
	bool m_bDebug = false;

	// ---------------------------------------------------------------------

	// Public: check if 'user' is allowed
	bool AcceptsUser(IEntity user)
	{
		// No requirements → allow
		if (!m_RequiredTags || m_RequiredTags.Count() == 0)
			return true;

		GAZ_KeycardComponent card = GAZ_KeycardComponent.FindKeycardOnUser(user);
		if (!card)
		{
			if (m_bDebug) Print("[GAZ_KeycardReader] No keycard on user → DENY");
			return false;
		}

		// Evaluate according to mode
		if (m_bAnyTagSatisfies)
		{
			for (int i = 0; i < m_RequiredTags.Count(); i++)
			{
				string tag = m_RequiredTags[i];
				if (tag.IsEmpty()) continue;
				if (card.HasTag(tag))
				{
					if (m_bDebug) Print(string.Format("[GAZ_KeycardReader] ANY match '%1' → ALLOW", tag));
					return true;
				}
			}
			if (m_bDebug) Print("[GAZ_KeycardReader] No required tag matched → DENY");
			return false;
		}
		else
		{
			// Require all tags
			for (int j = 0; j < m_RequiredTags.Count(); j++)
			{
				string need = m_RequiredTags[j];
				if (need.IsEmpty()) continue;
				if (!card.HasTag(need))
				{
					if (m_bDebug) Print(string.Format("[GAZ_KeycardReader] Missing required tag '%1' → DENY", need));
					return false;
				}
			}
			if (m_bDebug) Print("[GAZ_KeycardReader] All required tags present → ALLOW");
			return true;
		}
	}

	// Convenience: return a reference to the user's card (if any)
	GAZ_KeycardComponent GetUserCard(IEntity user)
	{
		return GAZ_KeycardComponent.FindKeycardOnUser(user);
	}
}