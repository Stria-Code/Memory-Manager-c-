#include "InputManager.h"


InputManager* InputManager::instance = nullptr;

InputManager* InputManager::GetInstance()
{
    if (!instance)
    {
        instance = new InputManager();
    }

    return instance;
}

InputManager::InputManager() 
{
    spacePressed = false;
    escapePressed = false;
    enterPressed = false;
    rPressed = false;
}

InputManager::~InputManager()
{
}

//sets keys to either pressed or released 
void InputManager::SetKeyDown(Key key, bool keyState)
{
    switch (key)
    {
    case SPACE:

        spacePressed = keyState;
        break;

    case ESCAPE:

        escapePressed = keyState;
        break;

    case ENTER:

        enterPressed = keyState;
        break;

    case R:

        rPressed = keyState;
        break;


    default:

        break;
    }
}

//function that returns current state of keys
bool InputManager::IsKeyPressed(Key key)
{
    switch (key)
    {
    case SPACE:

        return spacePressed;

    case ESCAPE:

        return escapePressed;

    case ENTER:

        return enterPressed;  

    case R:

        return rPressed;
      
    default:

        return false;
    }
}

