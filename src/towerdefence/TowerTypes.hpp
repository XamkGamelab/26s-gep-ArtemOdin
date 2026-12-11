#pragma once

namespace gep::towerdefence::towertypes
{
	enum class TowerType {
		Balanced,
		Fast,
		Range,
	};

	struct TowerConfig
	{
		const char* texturePath;

		float range = 8.0f;
		float damage = 20.0f;
		float fireRate = 1.0f;

		int buildPrice = 100;
		int upgradePrice = 100;

		bool targetFirst = true;
		bool targetLast = false;
		bool targetStrong = false;
	};
}