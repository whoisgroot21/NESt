#pragma once

#include <SDL2/SDL.h>

#include "core/Emulator.hpp"

class App
{
private:
	bool running;

	//do we even need this here?
	SDL_Window* window;
	SDL_Renderer* renderer;

	Emulator emu;



public:
	App();

	~App();

	//string???
	void run(const std::string& rom_path);


};