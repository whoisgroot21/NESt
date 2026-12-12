#include<iostream>

#include"App.hpp"


int main(int argc, char** argv)
{
	/*
	if(argc<2)
	{
		std::cout<<"Insufficient arguements"<<std::endl;
		std::cout<<"Usage: ./binary rom_path"<<std::endl;
		return 0;
	}
	//other rom stuff
	
	*/
	
	
	App app;
	//app.run(rom);

	//testing
	app.run("roms/HelloWorld.nes");

	return 0;
}