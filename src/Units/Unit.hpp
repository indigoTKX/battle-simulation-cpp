#pragma once

#include "ActionComponent/ActionComponent.hpp"

#include <System/Position.hpp>

#include <any>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sw
{
	using UnitId = std::uint32_t;

	class Unit : public std::enable_shared_from_this<Unit>
	{
	private:
		UnitId _id;
		Position _position;
		bool _pendingRemoval = false;

		std::vector<std::any> _components;
		std::vector<std::unique_ptr<ActionComponent>> _actions;

		std::weak_ptr<const Map> _map;
		std::weak_ptr<const UnitManager> _unitManager;
		std::weak_ptr<EventLog> _log;

	public:
		Unit(
			UnitId id,
			Position position,
			const std::weak_ptr<const Map>& map,
			const std::weak_ptr<const UnitManager>& unitManager,
			const std::weak_ptr<EventLog>& log) :
				_id(id),
				_position(position),
				_map(map),
				_unitManager(unitManager),
				_log(log)
		{}

		Unit(const Unit&) = delete;
		Unit& operator=(const Unit&) = delete;

		UnitId getId() const
		{
			return _id;
		}

		Position getPosition() const
		{
			return _position;
		}

		void setPosition(Position position)
		{
			_position = position;
		}

		void markForRemoval()
		{
			_pendingRemoval = true;
		}

		bool isPendingRemoval() const
		{
			return _pendingRemoval;
		}

		template <class Component>
		void addComponent(Component component)
		{
			if (findComponent<Component>())
			{
				throw std::logic_error("Unit already has this component");
			}

			_components.emplace_back(std::move(component));
		}

		template <class Component>
		Component* findComponent()
		{
			for (auto& component : _components)
			{
				if (auto* match = std::any_cast<Component>(&component))
				{
					return match;
				}
			}
			return nullptr;
		}

		template <class Action, class... Args>
		void addAction(Args&&... args)
		{
			_actions.push_back(std::make_unique<Action>(weak_from_this(), _map, _unitManager, _log, std::forward<Args>(args)...));
		}

		template <class Action>
		Action* findAction()
		{
			for (const auto& action : _actions)
			{
				if (auto* match = dynamic_cast<Action*>(action.get()))
				{
					return match;
				}
			}
			return nullptr;
		}

		bool tryAct(std::uint64_t tick);
	};
}
