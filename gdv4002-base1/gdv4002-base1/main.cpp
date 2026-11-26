#include "Engine.h"
#include "Keys.h"
#include <bitset>



// Function prototypes
void myUpdate(GLFWwindow* window, double tDelta);
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);


// Global Variables
std::bitset<5> keys{ 0x0 };

int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here
	//
	addObject("player", glm::vec2(-1.5f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), "Resources\\Textures\\player1_ship.png");

	addObject("enemy", glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.75f, 0.75f), "Resources\\Textures\\alien01.png");

	addObject("enemy", glm::vec2(1.0f, 0.0f), 0.0f, glm::vec2(0.75f, 0.75f), "Resources\\Textures\\alien01.png");

	addObject("enemy", glm::vec2(2.0f, 0.0f), 0.0f, glm::vec2(0.75f, 0.75f), "Resources\\Textures\\alien01.png");

	//addObject(
		//"player1"
		//);

	//addObject(
		//"player2"
	    //);

	//GameObject2D* player1Object = getObject("player1");
	//if (player1Object != nullptr) 
	//{
		// update player1 here
		//player1Object->position = glm::vec2(-1.0f, 1.0f);
		//player1Object->orientation = glm::radians(-30.0f);
		//player1Object->size = glm::vec2(1.5f, 1.5f);
		//player1Object->textureID = loadTexture("Resources\\Textures\\bumblebee.png");
	//}

	//GameObject2D* player2Object = getObject("player2");

	//if (player2Object != nullptr) 
	//{
		// update player2 here
		//player2Object->position = glm::vec2(1.0f, 1.0f);
		//player2Object->orientation = glm::radians(45.0f);
		//player2Object->size = glm::vec2(1.0f, 1.0f);
		//player2Object->textureID = loadTexture("Resources\\Textures\\alien01.png");
	//}

	//
	// Set callback functions
	setUpdateFunction(myUpdate);
	setKeyboardHandler(myKeyboardHandler);

	//
	

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

float enemyPhase[3] = { 1.0f, -1.0f, 0.0f };
float enemyPhaseVelocity[3] = { glm::radians(90.0f),
 glm::radians(90.0f),
 glm::radians(90.0f) };

void myUpdate(GLFWwindow* window, double tDelta)
{
	//float player1RotationSpeed = glm::radians(90.0f);
	//GameObject2D* player = getObject("player");
	//player->orientation += player1RotationSpeed * tDelta;
	GameObjectCollection enemies = getObjectCollection("enemy");
	for (int i = 0; i < enemies.objectCount; i++) 
	{

		enemies.objectArray[i]->position.y = sinf(enemyPhase[i]); // assume phase stored in radians so no conversion needed

		enemyPhase[i] += enemyPhaseVelocity[i] * tDelta;
	}

}

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	// Check if the key was just pressed
	if (action == GLFW_PRESS) {

		// now check which key was pressed...
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// If escape is pressed tell GLFW we want to close the window(and quit)
				glfwSetWindowShouldClose(window, true);
			break;
		case GLFW_KEY_W:
			keys[Key::W] = true;
			break;

		}
	}
	// If not pressed, check the key has just been released
	else if (action == GLFW_RELEASE) {
		// handle key release events
		switch (key)
		{
		case GLFW_KEY_W:
			keys[Key::W] = false;
			break;
		}

	}
}
