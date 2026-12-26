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

	/*
	//testing cpu
	while(true)
	{

        std::this_thread::sleep_for(std::chrono::seconds(1));
		emu.step();
	}
	*/


	if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
	{
		//SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init failed: %s", SDL_GetError());
		std::cerr << "Failed to initialize SDL" << std::endl;
		return;
	}
	
	if(!SDL_CreateWindowAndRenderer("NESt",  WIDTH*SCALE, HEIGHT*SCALE, NULL, &window, &renderer))
	{
		std::cerr << "Failed to create window and renderer" << std::endl;
		return;
	}



	SDL_Event event;

	while(running)
	{
		while(SDL_PollEvent(&event))
		{
			if(event.type==SDL_EVENT_QUIT)
				running=false;
		}

		emu.step();
	}


    SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}
