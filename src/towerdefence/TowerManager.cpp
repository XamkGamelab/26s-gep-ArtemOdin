#include "TowerManager.hpp"
#include "components/SpriteRenderer.hpp"
#include "core/Scene.hpp"
#include "core/ResourceManager.hpp"
#include "core/UIManager.hpp"
#include "core/game_object.hpp"
#include "components/TowerRange.hpp"
#include "components/Tower.hpp"
#include <SDL3/SDL_log.h>

namespace gep::towerdefence
{
	using game_object = core::game_object;
	using Scene = core::Scene;
	using TowerRange = core::component::TowerRange;
	using SpriteRenderer = core::component::SpriteRenderer;
	using Tower = core::component::Tower;
	using ResourceManager = core::ResourceManager;
	using UIManager = core::UIManager;

	auto TowerManager::Start() noexcept -> void
	{
		towerConfigs[TowerType::Balanced] = { "assets/textures/towers/Balanced.png", 2.5f, 20.0f, 0.8f, 100, 80, true, false, false };
		towerConfigs[TowerType::Fast] = { "assets/textures/towers/Fast.png", 2.0f, 7.0f, 0.25f, 150, 120, false, true, false };
		towerConfigs[TowerType::Range] = { "assets/textures/towers/Range.png", 4.2f, 90.0f, 3.0f, 200, 160, false, false, true };

		glm::vec3 backgroundPos = glm::vec3{ 0.0f, -4.0f, 0.0f };

		shopBackGround = UIManager::instance().CreateUIElement("ShopBackground", backgroundPos);

		shopBackGround->CreateImage(nullptr, glm::vec4{ 0.5f, 0.0f, 0.5f, 0.25f }, glm::vec3{0.0f, -0.45f, 0.0f}, glm::vec3{ 2.25f }, glm::vec2{ 10.0f, 1.0f });

		CreateShopElement(TowerType::Balanced,"BALANCED: ", backgroundPos, -3.0f);
		CreateShopElement(TowerType::Fast,"FAST: ", backgroundPos, 0.0f);
		CreateShopElement(TowerType::Range,"RANGE: ", backgroundPos, 3.0f);
	}

	auto TowerManager::CreateShopElement(TowerType type, const char* name, glm::vec3 backgroundPos,  float offset) noexcept -> void
	{
		const TowerConfig* config = &towerConfigs.at(type);

		glm::vec3 position = glm::vec3{offset, 0.0f, 0.0f } + backgroundPos;

		UIElement* shopTowerElement = UIManager::instance().CreateUIElement("ShopTower", position);

		shopTowerElement->CreateImage(config->texturePath, glm::vec4{ 1.0f,1.0f,1.0f,1.0f }, glm::vec3{ 0.0f }, glm::vec3{ 1.0f }, glm::vec3{ 1.0f });

		shopTowerElement->CreateText((name + std::to_string(config->buildPrice)).c_str(), SDL_Color(255, 255, 255, 255), glm::vec3{ 0.0f, -0.75f, 0.0f }, 0.3f);

		towerShopElements[type] = shopTowerElement;

		shopTowerElement->SetInteractable(false);
	}


	auto TowerManager::Update(float deltaTime) noexcept -> void
	{

	}

	auto TowerManager::UpdateMenu(int money) noexcept -> void
	{
		for (const auto& [key, value] : towerShopElements)
		{
			value->SetActive(true);
		}

		if(money >= towerConfigs[TowerType::Balanced].buildPrice)
			towerShopElements[TowerType::Balanced]->SetInteractable(true);
		else
			towerShopElements[TowerType::Balanced]->SetInteractable(false);


		if (money >= towerConfigs[TowerType::Fast].buildPrice)
			towerShopElements[TowerType::Fast]->SetInteractable(true);
		else
			towerShopElements[TowerType::Fast]->SetInteractable(false);


		if (money >= towerConfigs[TowerType::Range].buildPrice)
			towerShopElements[TowerType::Range]->SetInteractable(true);
		else
			towerShopElements[TowerType::Range]->SetInteractable(false);
	}

	auto TowerManager::EnemyRemoved(Enemy* enemy) noexcept -> void
	{
		for (const auto& towerRange : spawnedTowerRanges)
		{
			towerRange->GetTower()->EnemyRemoved(enemy);
		}
	}

	auto TowerManager::SpawnTower(glm::vec3 position, TowerType type) noexcept -> TowerRange*
	{
		for (const auto& [key, value] : towerShopElements)
		{
			value->SetActive(false);
		}

		TowerConfig* config = &towerConfigs[type];

		//SDL_Log("Spawning Tower of range %f ", config->range);

		game_object* towerObject = Scene::instance().create_gameobject("Tower", position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(1.0f));
		SpriteRenderer* towerSprite = towerObject->add_component<SpriteRenderer>(2);
		renderer::texture* towerTexture = core::ResourceManager::instance().load_texture(config->texturePath);
		if (towerTexture != nullptr)
			towerSprite->set_texture(towerTexture);
		//towerSprite->set_color(glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));
		Tower* towerComponent = towerObject->add_component<Tower>(config);



		game_object* towerRangeObject = Scene::instance().create_gameobject("TowerRange", position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(1.0f));
		SpriteRenderer* towerRangeSprite = towerRangeObject->add_component<SpriteRenderer>(1);
		renderer::texture* rangeTexture = core::ResourceManager::instance().load_texture("assets/textures/towers/TowerRange.png");
		if (rangeTexture != nullptr)
			towerRangeSprite->set_texture(rangeTexture);
		towerRangeSprite->set_color(glm::vec4(0.0f, 0.0f, 0.0f, 0.1f));
		TowerRange* towerRangeComponent = towerRangeObject->add_component<TowerRange>(towerComponent);

		spawnedTowerRanges.push_back(towerRangeComponent);

		return towerRangeComponent;
	}

	auto TowerManager::RemoveTower(TowerRange* towerRange) noexcept -> void
	{
		SDL_Log("REMOVING TOWER");

		auto start = spawnedTowerRanges.begin();
		auto end = spawnedTowerRanges.end();
		for (auto i = start; i != end; i++)
		{
			TowerRange* spawnTower = *i;
			if (spawnTower == towerRange)
			{
				spawnedTowerRanges.erase(i);
				break;
			}
		}

		Scene::instance().remove_gameobject(towerRange->GetTower()->get_game_object());
		Scene::instance().remove_gameobject(towerRange->get_game_object());

		towerRange->TowerRemoved();

	}

	auto TowerManager::ShowRanges(bool value) noexcept -> void 
	{
		for (const auto& towerRange : spawnedTowerRanges)
		{
			towerRange->ShowRange(value);
		}
	}

	auto TowerManager::StartNewGame() noexcept -> void
	{
		if (spawnedTowerRanges.size() > 0)
		{
			int size = spawnedTowerRanges.size();
			std::vector<TowerRange*> towers = spawnedTowerRanges;
			for (int i = 0; i < size; i++)
			{
				RemoveTower(towers[i]);
			}
			spawnedTowerRanges.clear();
		}
	
	}
}