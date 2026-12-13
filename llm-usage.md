DATE 2026.12.6:

* Model: GPT-6.2.
* Target: The relevant baseline system.
* Purpose: I wanted it to find the issue in the implementation of differentiating an IDrawableComponent from a normal component.
* Prompt: Screenshot of an exception and a code snippet.
* Output: Received a suggestion to replace "if" with "if constexpr".
* Usage: I used the straight forward proposed solution.
* Verification: In addition to its response, I googled the difference between these two to understand it more.
* My understanding: The if statement tried to put a normal component into a IDrawableComponent vector that wasn't valid, because the compiler was checking both variants even if one of these was not correct.



DATE 2026.12.6:

* Model: GPT-6.2.
* Target: Implementation task.
* Purpose: I wanted to know how to make a system similar to prefubs in Unity.
* Prompt: How to make different configurations in c++ with enums types.
* Output: Received a suggestion to make a separate class that contains an enum and a struct.
* Usage: I used the straight forward proposed solution and modified the fields for my needs.
* Verification: The solution was quite similar to those that could be done in a different coding language, so verification was not really needed.
* My understanding: This class contains all the needed parameters which I then set up in code and put into std::map to access them based on the enum.



DATE 2026.12.7:

* Model: GPT-6.2.
* Target: The relevant baseline system.
* Purpose: The system was giving exceptions when trying to delete a game object.
* Prompt: Asking to find an issue with deleting a game\_object, screenshot of the exception.
* Output: Received a suggestion to make the deletion of objects delayed using std::erase\_if based on a flag inside a game\_object.
* Usage: I used the suggestion, but modified it to fit my existing delete function so the call itself is the same from other classes.
* My understanding: Before the fix, if an object was deleted inside the update loop but there is also an object that needs to access it, it would throw an exception when it's turn to call the Update function comes that needs the object that was deleted before.





DATE 2026.12.9:

* Model: GPT-6.2.
* Target: Gameplay feature.
* Purpose: Error trying to convert a keyboard's number press into a Enum of TowerType.
* Prompt: Pasting a code snippet that I know is incorrect to get a correct way of doing it in cpp.
* Output: Received a straight-forward way of doing it using static cast.
* Usage: I used the suggestion directly.
* My understanding: It simply casts an integer into a Enum type using static\_cast<TowerType>. 



DATE 2026.12.10:

* Model: GPT-6.2.
* Target: Gameplay feature.
* Purpose: Error trying to get a tower's confing from a map.
* Prompt: Pasting a code snippet that I know is incorrect to get a correct way of doing it in cpp.
* Output: Received a straight-forward way of doing it using at(type) instead of \[type] and a suggestion to remove noexcept.
* Usage: I used the suggestion directly.
* My understanding: The std::map's \[] does not work with const methods and at() throws an exception if the key is absent so it's better not to include noexcept.





DATE 2026.12.12:

* Model: GPT-6.2.
* Target: The relevant baseline system.
* Purpose: Making a font for SDL\_ttf that would be accusable from different places of the project to use instead of #define that was used in an SDL\_ttf tutorial.
* Prompt: How to make a static variable for font in game.cpp class.
* Output: Received a suggestion to add an inline static pointer.
* Usage: I used the suggestion, but without a separate Get function to make it simpler.
* My understanding: Static makes it available without accessing any instances of game.cpp, inline makes it definition be present inside the header itself.



DATE 2026.12.12:

* Model: GPT-6.2.
* Target: The relevant baseline system.
* Purpose: Fixing an error while creating a texture within UIElement object.
* Prompt: A screenshot that shows an error and the line it refers to.
* Output: Received a suggestion to make a texture a unique pointer instead of a local pointer.
* Usage: I used the suggestion directly.
* My understanding: Making a locally created texture would leave an empty pointer of the texture in the SpriteRenderer class when the script exits the function. Unique pointer in this case is better, because it only gets deleted with the UIElement that holds it and my solution never destroys UIElement objects because they are persistent UI.





DATE 2026.12.13:

* Model: GPT-6.2.
* Target: Gameplay feature.
* Purpose: Making a vector for path for enemies, points for placing towers, balancing enemy and tower configs.
* Prompt: Create a list of points for enemies and towers, balance out the enemy and tower for the gameplay.
* Output: Received two lists of vector3 and suggestions about enemy and tower stats.
* Usage: I used the suggestion, but removed some tower points to make them fit into 10 numbers of the keyboard and I didn't use its suggestion on the health and currency.
* My understanding: The balancing is still off, but it works for demonstration of the gameplay.





DATE 2026.12.13:

* Model: GPT-6.2.
* Target:  The relevant baseline system.
* Purpose: Making a screen aspect stay the same after the window is resized. Tried doing it myself using SDL\_SetWindowSize but it gave me empty areas.
* Prompt: Pasted a code snippet that I knew was incorrect to get a reason.
* Output: It recommended me to use SDL\_SetWindowAspectRatio instead of setting the window size manually and to set a new viewport size during the SDL\_EVENT\_WINDOW\_PIXEL\_SIZE\_CHANGED event.
* Usage: I used the suggestion directly.
* My understanding: SetWindowSize only changes the pc window's size but not the viewport where the game happens in. It's also recommended to change the viewport size under SDL\_EVENT\_WINDOW\_PIXEL\_SIZE\_CHANGED to work with pixels than with physical window size and to not get into loop of window size change (?).











