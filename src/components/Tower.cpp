#include "Tower.hpp"
#include "core/Scene.hpp"
#include "core/ResourceManager.hpp"
#include "core/UIManager.hpp"
#include "core/game_object.hpp"
#include "components/SpriteRenderer.hpp"
#include <vector>

namespace gep::core::component
{
	using game_object = core::game_object;
	using Scene = core::Scene;
	using SpriteRenderer = core::component::SpriteRenderer;
	using ResourceManager = core::ResourceManager;

	Tower::Tower(game_object* gameobject, TowerConfig* towerConfig) : IComponent(gameobject), config(towerConfig)
	{
		Start();
	}

	Tower::~Tower()
	{
		if(upgradeElement)
	     	Scene::instance().remove_gameobject(upgradeElement->get_game_object());
	}

	auto Tower::Start() noexcept -> void
	{
		range = config->range;
		damage = config->damage;
		fireRate = config->fireRate;

		upgradePrice = config->upgradePrice;

		targetFirst = config->targetFirst;
		targetLast = config->targetLast;
		targetStrong = config->targetStrong;

	}
	auto Tower::SetUpgradeElement() noexcept -> void
	{
		upgradeElement = core::UIManager::instance().CreateUIElement("TowerUpgrade", owner->get_transform().get_position());

		upgradeElement->CreateText(("UPGRADE COST: " + std::to_string(upgradePrice)).c_str(), SDL_Color(255, 255, 0, 255), glm::vec3{ 0.0f, -0.6f, 0.0f }, 0.25f);

		upgradeElement->SetActive(false);
	
	}
	auto Tower::Update(float deltaTime) noexcept -> void
	{
		cooldown += deltaTime;
		fireEffectTimer += deltaTime;

		if (fireEffectObject != nullptr && fireEffectTimer >= fireEffectDuration)
		{
			//SDL_Log("Effect removed");
			Scene::instance().remove_gameobject(fireEffectObject);
			fireEffectObject = nullptr;
		}

		if (targetEnemy != nullptr)
		{
			owner->get_transform().LookAt(targetEnemy->get_game_object()->get_transform().get_position());

			if (cooldown >= fireRate)
			{
				FireEffect();
				targetEnemy->TakeDamage(damage);
				cooldown = 0.0f;
			}
		}

	}

	auto Tower::FireEffect() noexcept -> void
	{
		fireEffectTimer = 0;

		if (fireEffectObject != nullptr)
		{
			Scene::instance().remove_gameobject(fireEffectObject);
			fireEffectObject = nullptr;
		}

		glm::vec3 direction = glm::normalize(targetEnemy->get_game_object()->get_transform().get_position() - owner->get_transform().get_position());
		direction *= owner->get_transform().get_scale().x * 0.8f;

		fireEffectObject = Scene::instance().create_gameobject("FireEffect", owner->get_transform().get_position() + direction, 
			glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.2f, 0.2f, 0.2f));
		SpriteRenderer* fireSprite = fireEffectObject->add_component<SpriteRenderer>(3);
		fireSprite->set_color(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
		fireEffectObject->get_transform().LookAt(targetEnemy->get_game_object()->get_transform().get_position());
	}

	auto Tower::UpgradeTower() noexcept -> bool
	{
		if (towerLevel == maxTowerLevel)
			return false;

		range *= levelMultiplier;
		damage *= levelMultiplier;
		fireRate /= levelMultiplier;

		upgradePrice = static_cast<int>(upgradePrice * levelMultiplier);

		towerLevel++;

		if (towerLevel == maxTowerLevel)
			upgradeElement->ChangeText("UPGRADE MAXXED");
		else
		  upgradeElement->ChangeText(("UPGRADE COST: " + std::to_string(upgradePrice)).c_str());

		return true;
	}
}