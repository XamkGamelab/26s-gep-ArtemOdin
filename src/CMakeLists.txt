# src/CMakeLists.txt

# Streamline the build config by using the "GEP" as the target
add_executable(GEP
	main.cpp
	game.cpp
	input/input_system.cpp
    time/time_system.cpp
	renderer/shader.cpp
	renderer/renderer_2d.cpp
    renderer/texture.cpp
	renderer/camera.cpp
    core/transform.cpp
	core/IComponent.hpp
    core/IDrawableComponent.hpp
	core/game_object.hpp
    components/SpriteRenderer.cpp 
	core/ResourceManager.cpp
    core/Scene.cpp
	core/UIManager.cpp 
	core/UIElement.cpp
    components/Enemy.cpp 
	components/Tower.cpp
	components/TowerRange.cpp
	towerdefence/EnemyManager.cpp
	towerdefence/TowerManager.cpp
    towerdefence/GameManager.cpp
	towerdefence/EnemyTypes.hpp
    towerdefence/TowerTypes.hpp
     )

target_compile_features(GEP PRIVATE cxx_std_23)
target_link_libraries(GEP PRIVATE
    glm::glm-header-only
	SDL3::SDL3
	SDL3_image::SDL3_image
	SDL3_ttf::SDL3_ttf
	GLAD
)
target_include_directories(GEP PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
set(ASSETS_INPUT_DIRECTORY 
	"${CMAKE_SOURCE_DIR}/assets" 
	CACHE STRING "Input directory of in-game assets")

add_custom_target(CopyAssets
	COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different ${ASSETS_INPUT_DIRECTORY} $<TARGET_FILE_DIR:GEP>/assets
)

add_dependencies(GEP CopyAssets)