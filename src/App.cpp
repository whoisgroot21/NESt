#include"App.hpp"

#include<iostream>
#include<chrono>
#include<thread>

App::App()
{
	running=true;
}


App::~App()
{
	//
}

void App::run(const std::string& rom_path)
{
	emu.insert_cartridge(rom_path);

	//testing cpu
	while(true)
	{

        std::this_thread::sleep_for(std::chrono::seconds(1));
		emu.step();
	}



	/*
	if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
	{
		std::cerr << "Failed to initialize SDL" << std::endl;
		return;
	}
	
	window = SDL_CreateWindow("NESt", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH*SCALE, HEIGHT*SCALE, SDL_WINDOW_SHOWN);

	if(!window)
	{
		std::cerr << "Failed to create window" << std::endl;
		return;
	}

	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

	if(!renderer)
	{
		std::cerr << "Failed to create renderer" << std::endl;
		return;
	}

	SDL_Event event;

	emu.loadROM(rom_path);


	while(running)
	{
		while(SDL_PollEvent(&event))
		{
			if(event.type==SDL_QUIT)
				running=false;
		}

		emu.step();
	}


    SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	*/
}
