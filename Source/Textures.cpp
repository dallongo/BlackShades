/*
(c) 2008 Victor "ErV" Eremin, Voronezh, Russia.
mailto: ErV2005@rambler.ru, erv@box.vsi.ru
for non-ncommercial use only
*/
#include "Textures.h"
#include <SDL2/SDL_image.h>
#include <stdio.h>

GLuint loadTexture(const char* filename_, GLenum minFilter, GLenum magFilter){
	char filename[MAX_PATH];
	fix_filename(filename_, filename);

	GLuint tex = 0;
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);

	SDL_Surface *surface = IMG_Load(filename);
	if (!surface){
		fprintf(stderr, "couldn't load file %s!\n", filename);
		return 0;
	}

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	GLenum format = GL_RGBA;
	int internalFormat = GL_RGBA8;
	int bytesPerPixel = surface->format->BytesPerPixel;
	switch (bytesPerPixel){
		case (4):{
			if (surface->format->Rmask == 0x000000ff)
				format = GL_RGBA;
			else
				format = GL_BGRA;
			break;
		};
		case (3):{
			internalFormat = GL_RGB8;
			if (surface->format->Rmask == 0x000000ff)
				format = GL_RGB;
			else
				format = GL_BGR;
		};
	};

	//well, our textures are upside down. Fixing it here: row-by-row
	//flip with the surface's real pitch, so padded strides upload intact.
	if (SDL_LockSurface(surface) != 0){
		fprintf(stderr, "couldn't lock surface %s!\n", filename);
		SDL_FreeSurface(surface);
		return 0;
	}
	char *flipped = new char[(size_t)surface->pitch * surface->h];
	for (int y = 0; y < surface->h; y++){
		memcpy(&flipped[(size_t)(surface->h - 1 - y) * surface->pitch],
			(char *)surface->pixels + (size_t)y * surface->pitch,
			surface->pitch);
	}
	SDL_UnlockSurface(surface);

	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, surface->w, surface->h, 0, format, GL_UNSIGNED_BYTE, flipped);
	delete[] flipped;

	SDL_FreeSurface(surface);
	return tex;
}