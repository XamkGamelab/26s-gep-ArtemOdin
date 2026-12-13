#pragma once
#include "core/IComponent.hpp"
#include "core/game_object.hpp"
#include "Enemy.hpp"
#include "towerdefence/TowerTypes.hpp"
#include <vector>
#include "core/UIElement.hpp"

namespace gep::core::component
{

	class [[nodiscard]] Tower : public IComponent
	{
		using TowerConfig = towerdefence::towertypes::TowerConfig;
		using Enemy = gep::core::component::Enemy;
		using UIElement = core::UIElement;

	public:
		Tower(game_object* gameobject, TowerConfig* towerConfig);
		~Tower();

		Tower(const Tower&) = delete;
		Tower& operator=(const Tower&) = delete;

		auto Update(float deltaTime) noexcept -> void override;
		auto EnemyRemoved(Enemy* enemy) noexcept -> void
		{
			if (targetEnemy == enemy)
			{
				targetEnemy = nullptr;
			}
		
		}

		auto GetUpgradePrice() const noexcept -> int 
		{
			return upgradePrice;
		}

		auto SetUpgradeElement() noexcept -> void;

		auto UpgradeTower() noexcept -> bool;

		float range = 8.0f;
		float damage = 20.0f;
		float fireRate = 1.0f;

		int upgradePrice = 100;
		UIElement* upgradeElement = nullptr;

		bool targetFirst = true;
		bool targetLast = false;
		bool targetStrong = false;

		Enemy* targetEnemy = nullptr;

		float levelMultiplier = 1.1f;
		int towerLevel = 1;
		int maxTowerLevel = 5;

	private:

		auto Start() noexcept -> void;
		auto FireEffect() noexcept -> void;

		float cooldown = 0.0f;

		float fireEffectDuration = 0.25f;
		float fireEffectTimer = 0.0f;
		game_object* fireEffectObject = nullptr;
		TowerConfig* config;
	};


}