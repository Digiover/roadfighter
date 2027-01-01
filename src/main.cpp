/*  Copyright 2003-2009 Santi Ontanon <santi.ontanon@terra.es>
    Work continued by 2017 Carlos Donizete Froes [a.k.a coringao]

    This file is part of Road Fighter Remake.

    Road Fighter Remake is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    Road Fighter Remake is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Road Fighter Remake; if not, write to the Free Software
    Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301  USA
*/

#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#else
#include <sys/time.h>
#include <time.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#define SDL_MAIN_HANDLED	/* this file has its own WinMain */ 
#include "SDL.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"

#include "sound.h"

#include "CTile.h"
#include "CObject.h"
#include "CGame.h"
#include "CRoadFighter.h"
#include "auxiliar.h"
#include "arguments.h"

#include "debug.h"


/*						GLOBAL VARIABLES INITIALIZATION:							*/ 

const int REDRAWING_PERIOD=27;	/* This is for 35fps */ 
// const int REDRAWING_PERIOD=40;	/* This is for 25fps */ 

int SCREEN_X=512;
int SCREEN_Y=384;
const int COLOUR_DEPTH=32;
const char *application_name="Road Fighter Remake";

#ifdef _WIN32
bool fullscreen=true;
#else
bool fullscreen=false;
#endif

int init_time=0;
SDL_Window *window=0;
SDL_Renderer *renderer=0;
SDL_Texture *screen_texture=0;
SDL_Surface *screen_sfc;	/* the game draws here, present_screen() shows it */ 
CRoadFighter *game=0;

/*						AUXILIAR FUNCTION DEFINITION:							*/ 

bool create_screen_texture(void)
{
	if (screen_texture!=0) SDL_DestroyTexture(screen_texture);
	screen_texture=SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING,
									 SCREEN_X, SCREEN_Y);
	return screen_texture!=0;
} /* create_screen_texture */ 


SDL_Surface* initializeSDL(void)
{
	SDL_Surface *screen=0;

	SDL_SetMainReady();

	output_debug_message("Initializing SDL video subsystem.\n");
	if (SDL_Init(SDL_INIT_VIDEO)<0) {
		output_debug_message("Couldn't initialize video subsystem: %s\n", SDL_GetError());
		return 0;
	} /* if */ 
	atexit(SDL_Quit);
	// Set the environment variable SDL_VIDEODRIVER to override
	output_debug_message("SDL driver used: %s\n", SDL_GetCurrentVideoDriver());

	/* Without audio the game runs silently: */ 
	if (SDL_InitSubSystem(SDL_INIT_AUDIO)<0) {
		output_debug_message("Couldn't initialize audio subsystem: %s\n", SDL_GetError());
	} /* if */ 
	Sound_initialization();

	pause(1000);

	/* Fullscreen uses the desktop resolution; the renderer scales the picture: */ 
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	window=SDL_CreateWindow(application_name, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
							SCREEN_X, SCREEN_Y, (fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
	if (window!=0) renderer=SDL_CreateRenderer(window, -1, 0);
	if (renderer!=0 &&
		SDL_RenderSetLogicalSize(renderer, SCREEN_X, SCREEN_Y)==0 &&
		create_screen_texture()) {
		screen=SDL_CreateRGBSurface(0, SCREEN_X, SCREEN_Y, COLOUR_DEPTH, 0, 0, 0, 0);
	} /* if */ 

	if (screen==0) {
		output_debug_message("Couldn't set %ix%ix%i", SCREEN_X, SCREEN_Y, COLOUR_DEPTH);
		if (fullscreen) output_debug_message(",fullscreen,");
		output_debug_message(" video mode: %s\n", SDL_GetError());
		return 0;
	} /* if */ 
	output_debug_message("Set the video resolution to: %ix%ix%i", screen->w, screen->h,
						 screen->format->BitsPerPixel);
	if (fullscreen) output_debug_message(",fullscreen");
	output_debug_message("\n");

	if (fullscreen) SDL_ShowCursor(SDL_DISABLE);

	TTF_Init();

	return screen;
} /* initializeSDL */ 


void present_screen(void)
{
	SDL_UpdateTexture(screen_texture, 0, screen_sfc->pixels, screen_sfc->pitch);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);
	SDL_RenderCopy(renderer, screen_texture, 0, 0);
	SDL_RenderPresent(renderer);
} /* present_screen */ 


void toggle_fullscreen(void)
{
	if (SDL_SetWindowFullscreen(window, (fullscreen ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP))==0) {
		fullscreen=!fullscreen;
		SDL_ShowCursor(fullscreen ? SDL_DISABLE : SDL_ENABLE);
	} /* if */ 
} /* toggle_fullscreen */ 


void finalizeSDL()
{
	TTF_Quit();
	SDL_FreeSurface(screen_sfc);
	SDL_DestroyTexture(screen_texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
//	Sound_release();
	SDL_Quit();
} /* finalizeSDL */ 



#ifdef _WIN32
/* The game files are next to the .exe. Go there, so that the game can be
   started from any directory: */ 
void go_to_game_directory(void)
{
	static WCHAR path[32768];
	DWORD length=GetModuleFileNameW(0,path,32768);
	WCHAR *p;

	if (length==0 || length>=32768) return;
	p=wcsrchr(path,L'\\');
	if (p==0) return;
	p[1]=0;	/* keep the backslash: "C:\" is not the same as "C:" */ 
	SetCurrentDirectoryW(path);
} /* go_to_game_directory */ 


int PASCAL WinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    LPSTR lpCmdLine, int nCmdShow)
{
	go_to_game_directory();
	parse_arguments(__argc,__argv);

#else
int main(int argc, char** argv)
{
	setupTickCount();

	parse_arguments(argc,argv);
#endif

	int time,act_time;
	SDL_Event event;
    bool quit = false;


	time=init_time=GetTickCount();
	screen_sfc = initializeSDL();
	if (screen_sfc==0) return 0;

	game=new CRoadFighter();

	while (!quit) {
		while( SDL_PollEvent( &event ) ) {
            switch( event.type ) {
                /* Keyboard event */ 
                case SDL_KEYDOWN:
					// quit
					if (event.key.keysym.sym==SDLK_F12) {
						quit = true;
					}
					if (event.key.keysym.sym==SDLK_F4) {
						if ((SDL_GetModState()&KMOD_ALT)!=0) {
							quit=true;
						}
					}
#ifdef __APPLE__
                    // different quit shortcut on OSX: apple+Q
                    if (event.key.keysym.sym == SDLK_q) {
                        if ((SDL_GetModState()&KMOD_GUI) != 0) {
                            quit = true;
                        }
                    }
#endif
					// fullscreen
#ifdef __APPLE__
					if (event.key.keysym.sym == SDLK_f &&
						(SDL_GetModState()&KMOD_GUI)!=0) toggle_fullscreen();
#endif
					if (event.key.keysym.sym==SDLK_RETURN && event.key.repeat==0 &&
						(SDL_GetModState()&KMOD_ALT)!=0) toggle_fullscreen();
                    break;

                /* The graphics card lost its textures */ 
                case SDL_RENDER_DEVICE_RESET:
                    if (!create_screen_texture()) quit = true;
                    break;

                /* SDL_QUIT event (window close) */ 
                case SDL_QUIT:
                    quit = true;
                    break;
            } /* switch */ 
        } /* while */ 

		act_time=GetTickCount();
		if (act_time-time>=REDRAWING_PERIOD) {
			if ((act_time-init_time)>=1000) init_time=act_time;

			time+=REDRAWING_PERIOD;
			if ((act_time-time)>2*REDRAWING_PERIOD) time=act_time;
		
			if (!game->cycle()) quit=true;	
			SDL_SetClipRect(screen_sfc, 0);
			game->draw(screen_sfc);
			present_screen();
		} /* if */ 
		SDL_Delay(1);
	}

	delete game;

	finalizeSDL();

	return 0;
} /* main */ 


