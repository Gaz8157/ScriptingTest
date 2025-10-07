class GAZ_KeycardComponentClass : ScriptComponentClass {}

[ComponentEditorProps(category: "GameScripted/GAZ/Access", description: "Keycard component for access control items")]
class GAZ_KeycardComponent : ScriptComponent
{
	// Access level (1 = basic, 2 = medium, 3 = high, etc.)
	[Attribute("1", UIWidgets.EditBox, "Access level (1..N)", category: "Access")]
	int m_AccessLevel;

	// Optional tags for more granular control
	[Attribute(desc: "Additional access tags", category: "Access")]
	ref array<string> m_AccessTags;

	// Card name for display
	[Attribute("Keycard", UIWidgets.EditBox, "Card name for display", category: "Display")]
	string m_CardName;

	// Card description
	[Attribute("", UIWidgets.EditBox, "Card description", category: "Display")]
	string m_CardDescription;

	// ---------------------------------------------------------------------
	// Public API
	// ---------------------------------------------------------------------

	// Get access level
	int GetAccessLevel()
	{
		return m_AccessLevel;
	}

	// Check if card has specific tag
	bool HasTag(string tag)
	{
		if (!m_AccessTags || tag.IsEmpty()) return false;
		
		for (int i = 0; i < m_AccessTags.Count(); i++)
		{
			if (m_AccessTags[i] == tag)
				return true;
		}
		return false;
	}

	// Check if card has required access level
	bool HasAccessLevel(int requiredLevel)
	{
		return m_AccessLevel >= requiredLevel;
	}

	// Get card name
	string GetCardName()
	{
		return m_CardName;
	}

	// Get card description
	string GetCardDescription()
	{
		return m_CardDescription;
	}

	// Add a tag to the card
	void AddTag(string tag)
	{
		if (tag.IsEmpty()) return;
		
		if (!m_AccessTags)
			m_AccessTags = new array<string>();
		
		// Avoid duplicates
		if (m_AccessTags.Find(tag) == -1)
			m_AccessTags.Insert(tag);
	}

	// Remove a tag from the card
	void RemoveTag(string tag)
	{
		if (!m_AccessTags) return;
		
		int index = m_AccessTags.Find(tag);
		if (index != -1)
			m_AccessTags.RemoveOrdered(index);
	}

	// ---------------------------------------------------------------------
	// Static helpers for inventory scanning
	// ---------------------------------------------------------------------

	// Find keycard component on user (optimized for server performance)
	static GAZ_KeycardComponent FindKeycardOnUser(IEntity user)
	{
		if (!user) return null;

		// First check: component directly on user
		GAZ_KeycardComponent card = GAZ_KeycardComponent.Cast(user.FindComponent(GAZ_KeycardComponent));
		if (card) return card;

		// Second check: inventory scanning (optimized)
		InventoryStorageManagerComponent inv = InventoryStorageManagerComponent.Cast(
			user.FindComponent(InventoryStorageManagerComponent)
		);
		if (!inv) return null;

		// Get all items efficiently
		array<IEntity> items = {};
		inv.GetItems(items);

		// Scan items for keycard component
		foreach (IEntity item : items)
		{
			if (!item) continue;
			
			card = GAZ_KeycardComponent.Cast(item.FindComponent(GAZ_KeycardComponent));
			if (card) return card;
		}

		return null;
	}

	// Check if user has keycard with required level
	static bool UserHasAccessLevel(IEntity user, int requiredLevel)
	{
		GAZ_KeycardComponent card = FindKeycardOnUser(user);
		if (!card) return false;
		
		return card.HasAccessLevel(requiredLevel);
	}

	// Check if user has keycard with specific tag
	static bool UserHasTag(IEntity user, string tag)
	{
		GAZ_KeycardComponent card = FindKeycardOnUser(user);
		return card && card.HasTag(tag);
	}
}
