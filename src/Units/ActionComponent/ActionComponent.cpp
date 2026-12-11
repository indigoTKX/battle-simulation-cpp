#include "ActionComponent.hpp"

namespace sw
{
	ActionComponent::ActionComponent(
		const std::weak_ptr<Unit>& owner,
		const std::weak_ptr<const Map>& map,
		const std::weak_ptr<const UnitManager>& unitManager,
		const std::weak_ptr<EventLog>& log) :
			_owner(owner),
			_map(map),
			_unitManager(unitManager),
			_log(log)
	{}
}
