#ifndef SC_GAMEOVER_H_INCLUDED
#define SC_GAMEOVER_H_INCLUDED

void sc_gameover() {
	glBindTexture(GL_TEXTURE_2D, spritesheet.name);
	
	const char que_mal[]      = "QUE MAL!";
	const char puntuacion[]   = "PUNTUACION:";
	const char m_puntuacion[] = "MEJOR PUNTUACION:";
	const char prompt[] 	  = "ARRIBA:REINTENTAR\nABAJO: INICIO";

	text_spacingy = CELL_SIZE / 2;

	music_stop();
	#ifdef DEBUG
	clear_buf();

	draw_f(7,1, que_mal, lstrlen(que_mal));
	#endif // DEBUG

	render_clear();
	text_size = CELL_SIZE;
	text_spacingx = CELL_SIZE;
	text_render(WIN_WIDTH / 2 - (text_spacingx * (lstrlen(que_mal) + 1)) / 2, 0, que_mal);
	text_size = CELL_SIZE / 2;
	text_spacingx = CELL_SIZE / 3;
	text_render(0, CELL_SIZE * 2, puntuacion);
	number_render(0, CELL_SIZE * 3, SCORE_LENGTH, score);
	text_render(0, CELL_SIZE * 4, m_puntuacion);
	number_render(0, CELL_SIZE * 5, SCORE_LENGTH, hi_score);
	text_render(0, CELL_SIZE * 7, prompt);
	render();

	while (gameon) {
		events_chk();
		if (INP_P1_UP_PRESSED) {
			curr_scene = &sc_game1p;
			goto end;
		} else if (INP_P1_DOWN_PRESSED) {
			curr_scene = &sc_title;
			goto end;
		}
	end:
		music_play(MUSIC_SONG1_START);
		return;
	}
}

#endif // SC_GAMEOVER_H_INCLUDED