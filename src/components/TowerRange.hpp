#pragma once
#include "core/IComponent.hpp"
#include "core/game_object.hpp"
#include "components/Tower.hpp"
#include "components/Enemy.hpp"
#include <vector>

namespace gep::core::component
{

	class [[nodiscard]] TowerRange : public IComponent
	{

	public:
		TowerRange(game_object* gameobject, Tower* tower);
		~TowerRange();

		TowerRange(const TowerRange&) = delete;
		TowerRange& operator=(const TowerRange&) = delete;

		auto Update(float deltaTime) noexcept -> void override;

		auto UpdateRange() noexcept -> void;

		auto GetTower() const noexcept -> Tower* 
		{
			return tower;
		}
		
		auto GetUpgradePrice() const noexcept -> int
		{
			return tower->upgradePrice;
		}

		auto GetUpgradeElement() const noexcept -> UIElement*
		{
			return tower->upgradeElement;
		}
		
		auto ShowRange(bool value) noexcept -> void;

		auto ActivateRange() noexcept -> void 
		{
			activated = true;
		}

		auto TowerRemoved() noexcept -> void
		{
			tower = nullptr;
		}

		auto UpgradeTower() noexcept -> bool;

		auto GameOver() noexcept -> void;

	private:

		auto Start() noexcept -> void;

		Tower* tower;

		std::vector<Enemy*> enemiesInRange;

		bool activated = false;

	};


}