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

#include <SDL3/SDL.h>
#include "sound.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"

#include "debug.h"
#include "filehandling.h"

#ifdef KITSCHY_DEBUG_MEMORY 
#include "debug_memorymanager.h"
#endif

#define N_CHANNELS	8


bool sound_enabled=false;
MIX_Mixer *mixer=0;
MIX_Track *channels[N_CHANNELS];
MIX_Track *music_channel=0;


bool Sound_initialization(void)
{
	int i;

	output_debug_message("Initializing SDL_mixer.\n");

	/* This starts the audio subsystem of SDL as well: */ 
	if (MIX_Init()) mixer=MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,0);
	if (mixer==0) {
		output_debug_message("Unable to open audio: %s\n", SDL_GetError());
		output_debug_message("Running the game without audio.\n");
		MIX_Quit();
		return false;
	} /* if */ 

	for(i=0;i<N_CHANNELS;i++) channels[i]=MIX_CreateTrack(mixer);
	music_channel=MIX_CreateTrack(mixer);
	sound_enabled=true;

	output_debug_message("Audio driver used: %s\n", SDL_GetCurrentAudioDriver());

	return true;
} /* Sound_initialization */ 


void Sound_release(void)
{
	if (sound_enabled) {
		sound_enabled=false;
		MIX_DestroyMixer(mixer);	/* this destroys the channels too */ 
		mixer=0;
		MIX_Quit();
	} /* if */ 
} /* Sound_release */ 


/* a check to see if file is readable and greater than zero */
static bool file_check(const char *fname)
{
	FILE *fp;

	if ((fp=f1open(fname, "r", GAMEDATA))!=NULL) {
		if (fseek(fp,0L, SEEK_END)==0 && ftell(fp)>0) {
  			fclose(fp);
			return true;
		} /* if */ 
		/* either the file could not be read (==-1) or size was zero (==0) */ 
		output_debug_message("ERROR in file_check(): the file %s is corrupted.\n", fname);
		fclose(fp);
		exit(1);
	} /* if */ 
	return false;
} /* file_check */ 


/* Loads a sound file. Music is decoded while it plays (predecode=false): */ 
static MIX_Audio *load_audio(const char *file,bool predecode)
{
	static const char *ext[6]={".WAV",".OGG",".MP3",".wav",".ogg",".mp3"};
	char name[256];
	int i;

	for(i=0;i<6;i++) {
		snprintf(name,sizeof(name),"%s%s",file,ext[i]);
		if (file_check(name)) {
			MIX_Audio *audio=MIX_LoadAudio(mixer,name,predecode);
			if (audio==0) output_debug_message("ERROR: could not load %s: %s\n",name,SDL_GetError());
			return audio;
		} /* if */ 
	} /* for */ 

	output_debug_message("ERROR: could not find the sound file %s.(wav|ogg|mp3)\n",file);
	exit(1);
} /* load_audio */ 


SOUNDT Sound_create_sound(const char *file)
{
	if (!sound_enabled) return 0;
	return load_audio(file,true);
} /* Sound_create_sound */ 


/* A sound that is still playing is deleted when it is done: */ 
void Sound_delete_sound(SOUNDT s)
{
	if (sound_enabled) MIX_DestroyAudio(s);
} /* Sound_delete_sound */ 


int Sound_play(SOUNDT s)
{
	return Sound_play_pitched(s,-1,1.0F,1.0F,1.0F);
} /* Sound_play */ 


int Sound_play_pitched(SOUNDT s,int channel,float pitch,float left,float right)
{
	MIX_StereoGains gains;

	if (!sound_enabled || s==0) return -1;

	if (channel==-1) {
		for(channel=0;channel<N_CHANNELS && MIX_TrackPlaying(channels[channel]);channel++);
		if (channel==N_CHANNELS) return -1;
	} /* if */ 

	gains.left=left;
	gains.right=right;
	MIX_StopTrack(channels[channel],0);
	MIX_SetTrackAudio(channels[channel],s);
	MIX_SetTrackFrequencyRatio(channels[channel],pitch);
	MIX_SetTrackStereo(channels[channel],&gains);
	if (!MIX_PlayTrack(channels[channel],0)) return -1;

	return channel;
} /* Sound_play_pitched */ 


void Sound_stop(int channel)
{
	if (sound_enabled && channel>=0 && channel<N_CHANNELS) MIX_StopTrack(channels[channel],0);
} /* Sound_stop */ 


void Sound_create_music(const char *f1,int times)
{
	MIX_Audio *music;
	SDL_PropertiesID options;

	if (!sound_enabled) return;

	Sound_release_music();
	music=load_audio(f1,false);
	if (music==0) return;

	options=SDL_CreateProperties();
	SDL_SetNumberProperty(options,MIX_PROP_PLAY_LOOPS_NUMBER,times);
	MIX_SetTrackAudio(music_channel,music);
	MIX_PlayTrack(music_channel,options);
	SDL_DestroyProperties(options);
	MIX_DestroyAudio(music);	/* the channel keeps it until it is done */ 
} /* Sound_create_music */ 


void Sound_release_music(void)
{
	if (sound_enabled) {
		MIX_StopTrack(music_channel,0);
		MIX_SetTrackAudio(music_channel,0);
	} /* if */ 
} /* Sound_release_music */ 


void Sound_music_volume(int volume)
{
	if (volume<0) volume=0;
	if (volume>SOUND_MAX_VOLUME) volume=SOUND_MAX_VOLUME;
	if (sound_enabled) MIX_SetTrackGain(music_channel,float(volume)/SOUND_MAX_VOLUME);
} /* Sound_music_volume */ 
