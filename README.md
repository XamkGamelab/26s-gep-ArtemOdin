##### Game concept: The game is a basic tower defense made with CMake, OpenGL, SDL3 and GLAD. Might need to rebuild the .exe to make it work after cloning.



#### Controls:

* Starting the game: To start, to restart the game or to continue it after a wave, press SPACE when the corresponding text appears.
* Building a tower: Press 1-3 to choose one available for purchase and then press the keyboard's number keys to select its location, then press ENTER to confirm or ESC to cancel.
* Upgrading a tower: Press U, then choose an occupied tower slot by pressing the keyboard's number keys, then press ENTER to confirm or ESC to cancel.



#### Gameplay functionality:

* Towers: There are three tower types available for building, which vary on their range, damage, fire rate and the enemy it chooses to target first (target last, target first or target the strongest enemy within its attack range). The tower types are Balanced, Fast, and Range. 
* Enemies: There are three enemy types available for spawning during the wave, which vary on their health, speed and reward that they give upon death. The enemy types are Balanced, Fast and Strong.
* Waves: There are 5 waves total which vary on their amount of enemies being spawned. After a wave is passed, a player can continue to the next one and is given money to buy or upgrade more towers.
* Health: Player gets his starting health which gets shortened once an enemy gets to his last point on the map. When all health is lost, the player is lost and can restart the game.



#### Implementation overview and decisions:

* Gameplay features were implemented into an existing baseline which was provided during the previous assignments. The decisions to implement underlying features were based on the similar features from Unity that needed to be implemented to replicate this familiar game engine. In addition to the baseline, I had to add some features that were required for the game to function, like making a UIElement class that can disable or dim the text and images attached to it like it is done in Unity (SetActive and SetInteractable only for them), adding SetParent() to the transform. The texture class now also has a second constructor variant that accepts the surface directly and not the texture path (for using unique text textures from UIElements). The Enemy, Tower and TowerRange classes were based on the IComponent to make them work similar to Monobehaviour classes. Classes that need to be persistent are all made into singletons (EnemyManager, GameManager and TowerManager). There are also separate classes for enemy and tower configurations to contain their data (EnemyTypes and TowerTypes). For handling text, I was using SDL\_ttf library to convert text into texture that was then used for a SpriteRenderer like a normal image. The screen is also fixed to a 16/9 aspect ratio.



#### References and credits:

* During this project, I was using a Unity Tower Defense tutorial as a reference while adapting it to my engineless environment and the existing baseline, also modifying some design decisions of the code structure and especially the UI logic. It was not a complete solution at all and the assignment still took 27 hours to do.



#### Implementation challenges

* The project was quite challenging because I am not used to working with a game engine without any interface and to address it I was sticking to adapting the functionality of a familiar game engine into this form. During the development, the hardest part was handling the exceptions that were caused by empty pointers and wrong memory accession, for this reason the deletion of objects happens only after the update function of every object has triggered and after that the objects marked for deletion are removed. The other challenging topic was the UI that needed to be located manually without any visual cues before starting the game, the UI of the game utilizes the same SpriteRenderer as the normal objects for both images and text.





