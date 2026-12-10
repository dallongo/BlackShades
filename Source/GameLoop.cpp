#include "Game.h"	



extern double multiplier;

extern int visions;

extern unsigned int gSourceID[100];

extern unsigned int gSampleSet[100];

extern Camera camera;

extern float rad2deg;

extern Fog fog;

extern int environment;

extern int slomo;

/********************> HandleKeyDown() <*****/

void	Game::HandleKeyDown( char theChar )

{

	XYZ facing;

	

	if(!mainmenu){

	switch( theChar )

	{

		case 'l': 
		        if(!lasersight==1){lasersight=1;}else{lasersight=0;} 
			
			break;

		case 'k':

			if(debug)timeremaining=0;

			break;

		

		case 'b':

			if(debug){

			alSourcePlay(gSourceID[soulinsound]);

			if(!slomo)slomo=1;

			else slomo=0;}

			if(slomo){

				alSourcef(gSourceID[knifesong], AL_PITCH, (ALfloat)(.5));

				alSourcef(gSourceID[shootsong], AL_PITCH, (ALfloat)(.5));

				alSourcef(gSourceID[zombiesong], AL_PITCH, (ALfloat)(.5));

			}

			if(!slomo){

				alSourcef(gSourceID[knifesong], AL_PITCH, (ALfloat)(1));

				alSourcef(gSourceID[shootsong], AL_PITCH, (ALfloat)(1));

				alSourcef(gSourceID[zombiesong], AL_PITCH, (ALfloat)(1));

			}

			break;

		case 'B':

			if(debug){

			alSourcePlay(gSourceID[soulinsound]);

			paused=1-paused;}

			break;

		case 'f':

			if(debug){

			alSourcePlay(gSourceID[souloutsound]);

			//Facing

			facing=0;

			facing.z=-1;

			

			facing=DoRotation(facing,-camera.rotation2,0,0);

			facing=DoRotation(facing,0,0-camera.rotation,0);

			for(int i=1;i<numpeople;i++){				

				if(person[i].skeleton.free!=1){

				if(findDistancefast(person[i].playercoords,person[0].playercoords)<1000){

				person[i].skeleton.free=1;

				person[i].longdead=1;

				for(int j=0;j<person[i].skeleton.num_joints;j++){

					person[i].skeleton.joints[j].position=DoRotation(person[i].skeleton.joints[j].position,0,person[i].playerrotation,0);

					person[i].skeleton.joints[j].position+=person[i].playercoords;

					person[i].skeleton.joints[j].realoldposition=person[i].skeleton.joints[j].position;

					person[i].skeleton.joints[j].velocity=DoRotation(person[i].skeleton.joints[j].velocity,0,person[i].playerrotation,0);

					person[i].skeleton.joints[j].velocity+=person[i].velocity;

					person[i].skeleton.joints[j].velocity+=facing*50;

					person[i].skeleton.joints[j].velocity.x+=abs(Random()%20)-10;

					person[i].skeleton.joints[j].velocity.y+=abs(Random()%20)-10;

					person[i].skeleton.joints[j].velocity.z+=abs(Random()%20)-10;

				}}}

			}}

			break;

		case 'X':

			if(debug){

			if(person[0].grenphase==0){

				person[0].ammo=-1;

				person[0].whichgun++;

				person[0].grenphase=0;

				person[0].reloads[person[0].whichgun]=3;

				if(person[0].whichgun>7)person[0].whichgun=0;

			}}

			break;

	}

	}

}




/* SDL2 keysyms are either plain ASCII values or scancode-masked values
   (SDL_SCANCODE_TO_KEYCODE, i.e. 0x40000000|n), and SDLK_LAST no longer
   exists, so the old direct-index table cannot be used; a linear pair
   table preserves the same SDL keysym -> Mac keycode mapping. */
struct SDLKeyEntry {
	int keysym;
	int mackey;
};

static const SDLKeyEntry sdlkeypairs[] = {
	{ SDLK_1, MAC_1_KEY },
	{ SDLK_2, MAC_2_KEY },
	{ SDLK_3, MAC_3_KEY },
	{ SDLK_4, MAC_4_KEY },
	{ SDLK_5, MAC_5_KEY },
	{ SDLK_6, MAC_6_KEY },
	{ SDLK_7, MAC_7_KEY },
	{ SDLK_8, MAC_8_KEY },
	{ SDLK_9, MAC_9_KEY },
	{ SDLK_0, MAC_0_KEY },
	{ SDLK_KP_1, MAC_NUMPAD_1_KEY },
	{ SDLK_KP_2, MAC_NUMPAD_2_KEY },
	{ SDLK_KP_3, MAC_NUMPAD_3_KEY },
	{ SDLK_KP_4, MAC_NUMPAD_4_KEY },
	{ SDLK_KP_5, MAC_NUMPAD_5_KEY },
	{ SDLK_KP_6, MAC_NUMPAD_6_KEY },
	{ SDLK_KP_7, MAC_NUMPAD_7_KEY },
	{ SDLK_KP_8, MAC_NUMPAD_8_KEY },
	{ SDLK_KP_9, MAC_NUMPAD_9_KEY },
	{ SDLK_KP_0, MAC_NUMPAD_0_KEY },
	{ SDLK_a, MAC_A_KEY },
	{ SDLK_b, MAC_B_KEY },
	{ SDLK_c, MAC_C_KEY },
	{ SDLK_d, MAC_D_KEY },
	{ SDLK_e, MAC_E_KEY },
	{ SDLK_f, MAC_F_KEY },
	{ SDLK_g, MAC_G_KEY },
	{ SDLK_h, MAC_H_KEY },
	{ SDLK_i, MAC_I_KEY },
	{ SDLK_j, MAC_J_KEY },
	{ SDLK_k, MAC_K_KEY },
	{ SDLK_l, MAC_L_KEY },
	{ SDLK_m, MAC_M_KEY },
	{ SDLK_n, MAC_N_KEY },
	{ SDLK_o, MAC_O_KEY },
	{ SDLK_p, MAC_P_KEY },
	{ SDLK_q, MAC_Q_KEY },
	{ SDLK_r, MAC_R_KEY },
	{ SDLK_s, MAC_S_KEY },
	{ SDLK_t, MAC_T_KEY },
	{ SDLK_u, MAC_U_KEY },
	{ SDLK_v, MAC_V_KEY },
	{ SDLK_w, MAC_W_KEY },
	{ SDLK_x, MAC_X_KEY },
	{ SDLK_y, MAC_Y_KEY },
	{ SDLK_z, MAC_Z_KEY },
	{ SDLK_F1, MAC_F1_KEY },
	{ SDLK_F2, MAC_F2_KEY },
	{ SDLK_F3, MAC_F3_KEY },
	{ SDLK_F4, MAC_F4_KEY },
	{ SDLK_F5, MAC_F5_KEY },
	{ SDLK_F6, MAC_F6_KEY },
	{ SDLK_F7, MAC_F7_KEY },
	{ SDLK_F8, MAC_F8_KEY },
	{ SDLK_F9, MAC_F9_KEY },
	{ SDLK_F10, MAC_F10_KEY },
	{ SDLK_F11, MAC_F11_KEY },
	{ SDLK_F12, MAC_F12_KEY },
	{ SDLK_RETURN, MAC_RETURN_KEY },
	{ SDLK_KP_ENTER, MAC_ENTER_KEY },
	{ SDLK_TAB, MAC_TAB_KEY },
	{ SDLK_SPACE, MAC_SPACE_KEY },
	{ SDLK_BACKSPACE, MAC_DELETE_KEY },
	{ SDLK_ESCAPE, MAC_ESCAPE_KEY },
	{ SDLK_LCTRL, MAC_CONTROL_KEY },
	{ SDLK_RCTRL, MAC_CONTROL_KEY },
	{ SDLK_LSHIFT, MAC_SHIFT_KEY },
	{ SDLK_RSHIFT, MAC_SHIFT_KEY },
	{ SDLK_CAPSLOCK, MAC_CAPS_LOCK_KEY },
	{ SDLK_LALT, MAC_OPTION_KEY },
	{ SDLK_RALT, MAC_OPTION_KEY },
	{ SDLK_PAGEUP, MAC_PAGE_UP_KEY },
	{ SDLK_PAGEDOWN, MAC_PAGE_DOWN_KEY },
	{ SDLK_INSERT, MAC_INSERT_KEY },
	{ SDLK_DELETE, MAC_DEL_KEY },
	{ SDLK_HOME, MAC_HOME_KEY },
	{ SDLK_END, MAC_END_KEY },
	{ SDLK_LEFTBRACKET, MAC_LEFT_BRACKET_KEY },
	{ SDLK_RIGHTBRACKET, MAC_RIGHT_BRACKET_KEY },
	{ SDLK_UP, MAC_ARROW_UP_KEY },
	{ SDLK_DOWN, MAC_ARROW_DOWN_KEY },
	{ SDLK_LEFT, MAC_ARROW_LEFT_KEY },
	{ SDLK_RIGHT, MAC_ARROW_RIGHT_KEY }
};

#define NSDLKEYPAIRS ((int)(sizeof(sdlkeypairs) / sizeof(sdlkeypairs[0])))

static unsigned char ourkeys[16];

void GetKeys(unsigned long *keys)
{
	/* this is just weird */
	memcpy(keys, ourkeys, sizeof(ourkeys));
}

static void DoSDLKey(Game *g, SDL_Event *event)
{
	int press = (event->type == SDL_KEYDOWN) ? 1 : 0;
	int mackey = -1;
	int index;
	int mask;
	int i;
	
	for (i = 0; i < NSDLKEYPAIRS; i++) {
		if (sdlkeypairs[i].keysym == event->key.keysym.sym) {
			mackey = sdlkeypairs[i].mackey;
			break;
		}
	}
	
	if (mackey != -1) {
		index = mackey / 8;
		mask = 1 << (mackey % 8);
		
		if (press) {
			ourkeys[index] |= mask;
		} else {
			ourkeys[index] &= ~mask;
		}
	}
	
}

static void ProcessSDLEvents(Game *g)
{
	SDL_Event event;
	
	if (SDL_PollEvent(&event)) {
		do {
			switch(event.type) {
				case SDL_KEYDOWN:
					if (event.key.keysym.sym == SDLK_RETURN &&
						event.key.keysym.mod & KMOD_ALT)
					{
						g->fullscreen = !g->fullscreen;
						SDL_SetWindowFullscreen(g->window, g->fullscreen ?
							(SDL_WindowFlags)(SDL_WINDOW_FULLSCREEN_DESKTOP | 0) : 0);
						break;
					}
					if (event.key.keysym.sym == SDLK_g &&
						event.key.keysym.mod & KMOD_CTRL)
					{
						g->mousegrabbed = !g->mousegrabbed;
						SDL_SetRelativeMouseMode(g->mousegrabbed ? SDL_TRUE : SDL_FALSE);
						SDL_ShowCursor(g->mousegrabbed ? SDL_DISABLE : SDL_ENABLE);
						break;
					}
					DoSDLKey(g, &event);
					break;
				case SDL_KEYUP:
					DoSDLKey(g, &event);
					break;
				case SDL_TEXTINPUT:
					if (event.text.text[0] && !(event.text.text[0] & 0x80)) {
						g->HandleKeyDown(event.text.text[0]);
					}
					break;
				case SDL_WINDOWEVENT:
					if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
						g->screenwidth = event.window.data1;
						g->screenheight = event.window.data2;
					}
					break;
				case SDL_QUIT:
					exit(0);
			}
		} while (SDL_PollEvent(&event));
	}
}	


/********************> EventLoop() <*****/

void	Game::EventLoop( void )

{


	unsigned char	theKeyMap[16];

	int colaccuracy,i;

	GLfloat oldmult;

	gQuit = false;

	while ( gQuit == false )

	{

		ProcessSDLEvents(this);
		

		start=TimerGetTime(&theTimer);

		

		colaccuracy=sps/framespersecond+1;

		if(colaccuracy>sps){colaccuracy=sps;}

		

		oldmult=multiplier;

		multiplier/=colaccuracy;

		for(i=0;i<(int)(colaccuracy+.5);i++){

			Tick();

		}

		multiplier=oldmult;

		

		if ( DrawGLScene())

                        SDL_GL_SwapWindow(window);

		else

			gQuit = true;

		oldmult=multiplier;	

		

		end=TimerGetTime(&theTimer);

		timetaken=end-start;

		framespersecond=600000000/timetaken;

		while(framespersecond>maxfps){

			end=TimerGetTime(&theTimer);

			timetaken=end-start;

			framespersecond=600000000/timetaken;

		}

		multiplier5=multiplier4;

		multiplier4=multiplier3;

		multiplier3=multiplier2;

		multiplier2=1/framespersecond;

		multiplier=(multiplier2+multiplier3+multiplier4+multiplier5)/4;

		if(multiplier>1)multiplier=1;

		if(multiplier<.00001)multiplier=.00001;

		if(visions==1&&mainmenu==0)multiplier/=3;

		if(slomo)multiplier*=.2;

		if(paused)multiplier=0;

		GetKeys( ( unsigned long * )theKeyMap );

		if ( IsKeyDown( theKeyMap, MAC_COMMAND_KEY )&&IsKeyDown( theKeyMap, MAC_Q_KEY )){

			gQuit = true;

			if(score>highscore){

				highscore=score;

				ofstream opstream("Data/Highscore");

		        opstream << highscore;

				opstream << "\n";

	        	opstream << beatgame;

				opstream.close();

			}

		}

		if ( IsKeyDown( theKeyMap, MAC_ESCAPE_KEY )){

			alSourcePause(gSourceID[rainsound]);

		

			mainmenu=1;

			alSourcePlay(gSourceID[souloutsound]);

			flashamount=1;

			flashr=1;flashg=1;flashb=1;

			alSourceStop(gSourceID[visionsound]);

			whichsong=mainmenusong;

			alSourceStop(gSourceID[knifesong]);

			alSourceStop(gSourceID[shootsong]);

			alSourceStop(gSourceID[zombiesong]);

			alSourceStop(gSourceID[mainmenusong]);

			alSourcef(gSourceID[knifesong], AL_MIN_GAIN, 0);

			alSourcef(gSourceID[shootsong], AL_MIN_GAIN, 0);

			alSourcef(gSourceID[zombiesong], AL_MIN_GAIN, 0);

			alSourcef(gSourceID[mainmenusong], AL_MIN_GAIN, 0);

			alSourcePlay(gSourceID[whichsong]);

			alSourcef(gSourceID[whichsong], AL_MIN_GAIN, 1);

		}

	}

}
