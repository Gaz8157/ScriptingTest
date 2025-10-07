class GAZ_AccessTagComponentClass : ScriptComponentClass {}

[BaseContainerProps()]
class GAZ_AccessTagComponent : ScriptComponent
{
	[Attribute("1", UIWidgets.EditBox, "Access level required by panels (1..N)")]
	int m_Level;

	// Static helper: check if 'user' has any keycard with level >= requiredLevel
	static bool UserHasAccess(IEntity user, int requiredLevel)
	{
		return GAZ_KeycardComponent.UserHasAccessLevel(user, requiredLevel);
	}
}