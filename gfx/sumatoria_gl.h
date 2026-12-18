#ifndef SUMATORIA_GL_INCLUDED
#define SUMATORIA_GL_INCLUDED

#include <wingdi.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include "graphics.h"
#include "lodepng.c"

#ifdef WINDOWS
	HGLRC gl_rendercontext = NULL;
	HDC   dev_context	   = NULL;
#endif // WINDOWS

const unsigned char spritesheet_embed[] = {
	#embed "spritesheet_v2.png"
};

texture_t spritesheet;
#ifdef ANIM_BACKGROUND
texture_t background;
#endif // ANIM_BACKGROUND

void gl_errorget();

void graphics_init() {
	glMatrixMode(GL_PROJECTION);
	#ifdef DEBUG
	printf("glMatrixMode(GLPROJECTION);\n");
	gl_errorget();
	#endif // DEBUG
	glLoadIdentity();
	#ifdef DEBUG
	printf("glLoadIdentity();\n");
	gl_errorget();
	#endif // DEBUG

	glOrtho(0.0, WIN_WIDTH, WIN_HEIGHT, 0.0, 1.0, -1.0);
	#ifdef DEBUG
	printf("glOrtho(0.0, WIN_WIDTH, WIN_HEIGHT, 0.0, 1.0, -1.0);\n");
	gl_errorget();
	#endif // DEBUG
	glMatrixMode(GL_MODELVIEW);
	#ifdef DEBUG
	printf("glMatrixMode(GL_MODELVIEW);\n");
	gl_errorget();
	#endif // DEBUG
	glLoadIdentity();
	#ifdef DEBUG
	printf("glLoadIdentity();\n");
	gl_errorget();
	#endif // DEBUG

	glClearColor(0.0, 0.0, 0.0, 1.0);
	#ifdef DEBUG
	printf("glClearColor(0.0, 0.0, 0.0, 1.0);\n");
	gl_errorget();
	#endif // DEBUG

	glEnable(GL_TEXTURE_2D);
	#ifdef DEBUG
	printf("glEnable(GL_TEXTURE_2D);\n");
	gl_errorget();
	#endif // DEBUG
	glEnable(GL_BLEND);
	#ifdef DEBUG
	printf("glEnable(GL_BLEND);\n");
	gl_errorget();
	#endif // DEBUG
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	#ifdef DEBUG
	printf("glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);\n");
	gl_errorget();
	#endif // DEBUG
	glDisable(GL_DEPTH_TEST);
	#ifdef DEBUG
	printf("glDisable(GL_DEPTH_TEST);\n");
	gl_errorget();
	#endif // DEBUG

	texture_free(&spritesheet);
	#ifdef DEBUG
	printf("texture_free(&spritesheet);\n");
	gl_errorget();
	#endif // DEBUG

	unsigned width = 256, height = 128;
	#ifdef DEBUG
	unsigned error =
	#endif // DEBUG
	lodepng_decode32(&spritesheet.tex, &width, &height, spritesheet_embed, sizeof spritesheet_embed);
	#ifdef DEBUG
	printf("Lodepng: %s\n", lodepng_error_text(error));
	#endif // DEBUG

	glGenTextures(1, &spritesheet.name);
	#ifdef DEBUG
	printf("glGenTextures(1, &spritesheet.name);\n");
	gl_errorget();
	#endif // DEBUG
	glBindTexture(GL_TEXTURE_2D, spritesheet.name);
	#ifdef DEBUG
	printf("glBindTexture(GL_TEXTURE_2D, spritesheet.name);\n");
	gl_errorget();
	#endif // DEBUG

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	#ifdef DEBUG
	printf("glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);\n");
	gl_errorget();
	#endif // DEBUG
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	#ifdef DEBUG
	printf("glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);\n");
	gl_errorget();
	#endif // DEBUG

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, spritesheet.tex);
	#ifdef DEBUG
	printf("glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, spritesheet.tex);\n");
	gl_errorget();
	GLint max_tex_size;
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_tex_size);
	printf("Spritesheet size is:                    %dx%d\n", width, height);
	printf("Max texture size on this graphics card: %d\n", max_tex_size);
	#endif // DEBUG

	text_spacingx = CELL_SIZE / 3;
    for (int8_t i = 0; i < 2; i++) {
        text_render(0, CELL_SIZE, languages[curr_language].grafix_ok);
        render();
    }
}

void render() {
	SwapBuffers(dev_context);
}

void render_clear() {
	glClear(GL_COLOR_BUFFER_BIT);
}

void texture_free(texture_t* s) {
	glDeleteTextures(1, &s->name);
	s->name = 0;
}

// float spritesheet_Ypos(int p, int div) {
// 	return (1.0 / div) * p;
// }

#define RECT_EMPTY(rect) (rect.startx == 0 && rect.starty == 0 && rect.endx == 0 && rect.endy == 0)

void metasprite_render(metasprite_t* ms, float x, float y, uint8_t _size) {
	if (ms == NULL) return;
	uint8_t i = 0;
	for (uint8_t j = 0; j < _size; j += _size / 2) for (uint8_t h = 0; h < _size; h += _size / 2) {
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		glTranslatef(x + h, y + j, 0.0);

		if (RECT_EMPTY(ms->areas[i])) {
			i++;
			continue;
		}

		glColor3f(ms->color3f[0], ms->color3f[1], ms->color3f[2]);

		glBegin(GL_QUADS);
			glTexCoord2f(ms->areas[i].startx, ms->areas[i].starty);
			glVertex2f(0.0, 0.0);
			glTexCoord2f(ms->areas[i].startx, ms->areas[i].endy);
			glVertex2f(0.0, _size / 2);
			glTexCoord2f(ms->areas[i].endx, ms->areas[i].endy);
			glVertex2f(_size / 2, _size / 2);
			glTexCoord2f(ms->areas[i].endx, ms->areas[i].starty);
			glVertex2f(_size / 2, 0.0);
		glEnd();

		i++;
	}
}

void text_render(float x, float y, const char* text, ...) {
    va_list args;
    va_start(args, text);

    int xi = 1;
	int yi = 1;
	for (int i = 0; text[i] != '\0'; i++, xi++) {
		if (text[i] == '-') {
			metasprite_render(&mspr_minussign, x + text_spacingx * xi, y + text_spacingy * yi, text_size);
		} else if (text[i] >= 'A' && text[i] <= 'Z') {
			metasprite_render(&letters[text[i] - 'A'], x + text_spacingx * xi, y + text_spacingy * yi, text_size);
		} else if (text[i] >= 'a' && text[i] <= 'z') {
			metasprite_render(&letters[text[i] - 'a'], x + text_spacingx * xi, y + text_spacingy * yi, text_size);
		} else if (text[i] == '\n') {
			yi++;
			xi = 0;
		}
	}

	va_end(args);
}

// Defined in languages.h.
float text_centeredposition(char* text) {
	return WIN_WIDTH / 2 - (lstrlen(text) * text_spacingx) / 2 - text_spacingx;
}

// Also defined in languages.h. :P
void init_centeredpositions() {
    for (int8_t i = 0; i < 2; i++) {
        text_size = CELL_SIZE;
        text_spacingx = CELL_SIZE;
        languages[i].title_centeredpos = text_centeredposition(languages[i].title);
        languages[i].toobad_centeredpos = text_centeredposition(languages[i].too_bad);
        text_size     = CELL_SIZE / 2;
        text_spacingx = CELL_SIZE / 3;
        languages[i].titleprompt_centeredpos = text_centeredposition(languages[i].title_prompt);
        languages[i].retry_centeredpos = text_centeredposition(languages[i].retry);
        languages[i].backtitle_centeredpos = text_centeredposition(languages[i].back_title);
		text_spacingx = CELL_SIZE / 2;
        languages[i].next_centeredpos = text_centeredposition(languages[i].next);
    }
}

void number_render(float x, float y, int length, int number) {
	// Convert the number to base 10, look up
	// the corresponding metasprite in the
	// numbers array, then render.
	for(uint64_t div = pow(10, length) / 10, xi = 1; div > 0; div /= 10, xi++) {
		metasprite_render (
			&numbers[number % (div * 10) / div],
			x + text_spacingx * xi,
			y + text_spacingy,
			text_size
		);
	}
}

#ifdef DEBUG
void gl_errorget() {
	GLenum error = glGetError();

	if (error != GL_NO_ERROR) {
		switch (error) {
			case GL_INVALID_ENUM:
			printf("Invalid enum!\n");
			break;
			case GL_INVALID_VALUE:
			printf("Invalid value!\n");
			break;
			case GL_INVALID_OPERATION:
			printf("Invalid operation!\n");
			break;
			case GL_NO_ERROR:
			printf("No error!\n");
			break;
			case GL_STACK_OVERFLOW:
			printf("Stack overflow!\n");
			break;
			case GL_STACK_UNDERFLOW:
			printf("Stack underflow!\n");
			break;
			case GL_OUT_OF_MEMORY:
			printf("Out of memory!\n");
			break;
			default:
			break;
		}
	}
}
#endif // DEBUG

#define SPRITESHEET_XPOS(pos) (1.0 / SPRITESHEET_XDIV) * pos
#define SPRITESHEET_YPOS(pos) (1.0 / SPRITESHEET_YDIV) * pos

metasprite_t mspr_quadnumber = {
	.areas = {
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4)}
	},
	.color3f = {1.0, 0.0, 0.2}
};

metasprite_t mspr_quadsign = {
	.areas = {
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4)}
	},
	.color3f = {0.1, 0.2, 0.3}
};

metasprite_t mspr_quadempty = {
	.areas = {
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4)}
	},
	.color3f = {0.2, 0.2, 0.12}
};

metasprite_t mspr_quadwhite = {
	.areas = {
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4)}
	},
	.color3f = {1.0, 1.0, 1.0}
};

metasprite_t mspr_quadtiny[3] = {
    {
        .areas = {
            {SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(2)},
			{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2)},
			{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(1)},
            {SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2)}
        },
        .color3f = {0.1, 0.5, 0.0}
    },
    {
        .areas = {
			{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(7)},
            {SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(7)},
			{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(6)},
            {SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(6)}
        },
        .color3f = {0.0, 0.1, 0.5}
    },
    {
        .areas = {
			{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(7)},
			{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(7)},
			{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(6)},
            {SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(6)}
        },
        .color3f = {0.5, 0.0, 0.1}
    }
};

metasprite_t mspr_leftborder = {
	.areas = {
		{0, 0, 0, 0}, {SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(5)},
		{0, 0, 0, 0}, {SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(6)}
	},
	.color3f = COLOR_WHITE
};

metasprite_t mspr_rightborder = {
	.areas = {
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(5)}, {0, 0, 0, 0},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(6)}, {0, 0, 0, 0}
	},
	.color3f = COLOR_WHITE
};

metasprite_t mspr_lowborder = {
	.areas = {
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(8)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(8)},
		{0, 0, 0, 0}, {0, 0, 0, 0}
	},
	.color3f = COLOR_WHITE
};

metasprite_t mspr_leftcorner = {
	.areas = {
		{0, 0, 0, 0}, {SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(8)},
		{0, 0, 0, 0}, {0, 0, 0, 0}
	},
	.color3f = COLOR_WHITE
};

metasprite_t mspr_rightcorner = {
	.areas = {
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(8)}, {0, 0, 0, 0},
		{0, 0, 0, 0},  {0, 0, 0, 0}
	},
	.color3f = COLOR_WHITE
};

//=============//
// ----------- //
// - NUMBERS - //
// ----------- //
//=============//

metasprite_t numbers[10] = {{
	.areas = { // 0
		{SPRITESHEET_XPOS(8), 0, 				   SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1)}, 
		{SPRITESHEET_XPOS(7), 0, 				   SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(7), 0},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(8), 0}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 1
		{0, 				  0, 				   SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(1), 0, 				   SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(1)},
		{0, 				  SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(1), 0, 					SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 2
		{SPRITESHEET_XPOS(2), 0, 				   SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(3), 0,			   	   SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 3
		{0, 				  SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(3)},
		{0, 				  SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 4
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(4)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 5
		{SPRITESHEET_XPOS(4), 0, 				   SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(5), 0, 				   SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 6
		{0, SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 7
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(4)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 8
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // 9
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(4), 0, SPRITESHEET_YPOS(3)}
	},
	.color3f = COLOR_WHITE
}};

metasprite_t mspr_minussign = {
	.areas = {
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(8)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(8)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(8), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(8), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(7)}
	},
	.color3f = COLOR_WHITE
};

metasprite_t letters[26] = {
{
	.areas = { // A
		{SPRITESHEET_XPOS(6), 0, 				 SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(7), 0, 				 SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // B
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(3)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // C
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // D
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // E
		{SPRITESHEET_XPOS(8), 0, SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(9), 0, SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(9), 0},
		{SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(10), 0}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // F
		{SPRITESHEET_XPOS(8), 0, SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(9), 0, SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(9), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // G
		{SPRITESHEET_XPOS(10), 0, SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(11), 0, SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // H
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // I
		{0, SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2), 0, SPRITESHEET_YPOS(1)},
		{0, SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(1), 0, SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // J
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(6)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // K
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(4)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // L
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(8),},
		{SPRITESHEET_XPOS(5), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(8),}

	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // M
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(6)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // N
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(4)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // O
		{SPRITESHEET_XPOS(8), 0, SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(7), 0, SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(7), 0},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(8), 0}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // P
		{0, SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(5)},
		{0, SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(6)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // Q
		{SPRITESHEET_XPOS(8), 0, SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(7), 0, SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(7), 0},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // R
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(2), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(3)},
		{SPRITESHEET_XPOS(10), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(11), SPRITESHEET_YPOS(3), SPRITESHEET_XPOS(12), SPRITESHEET_YPOS(4)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // S
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(5)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // T
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(7)},
		{0, SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(1), 0, SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // U
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(8)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(8), SPRITESHEET_YPOS(8)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // V
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // W
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(7), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(6), SPRITESHEET_YPOS(4)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // X
		{0, SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(6), 0, SPRITESHEET_YPOS(7)},
		{0, SPRITESHEET_YPOS(7), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(6)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(7), 0, SPRITESHEET_YPOS(6)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // Y
		{0, SPRITESHEET_YPOS(6), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(7)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(6), 0, SPRITESHEET_YPOS(7)},
		{0, SPRITESHEET_YPOS(1), SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(2)},
		{SPRITESHEET_XPOS(1), SPRITESHEET_YPOS(1), 0, SPRITESHEET_YPOS(2)}
	},
	.color3f = COLOR_WHITE
},
{
	.areas = { // Z
		{SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(4), SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(5)},
		{SPRITESHEET_XPOS(4), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(4)},
		{SPRITESHEET_XPOS(3), SPRITESHEET_YPOS(5), SPRITESHEET_XPOS(2), SPRITESHEET_YPOS(4)}
	},
	.color3f = COLOR_WHITE
}
};

#endif //SUMATORIA_GL_INCLUDED