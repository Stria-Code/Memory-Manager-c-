#pragma once


enum Key
{
	SPACE,
	ESCAPE,
	ENTER,
	R,
	UNKNOWN
};


class InputManager
{
public:

	static InputManager* GetInstance();

	void SetKeyDown(Key key, bool keyState);
	bool IsKeyPressed(Key key);

private:

	InputManager();
	~InputManager();

	static InputManager* instance;

	bool spacePressed;
	bool escapePressed;
	bool enterPressed;
	bool rPressed;
};

