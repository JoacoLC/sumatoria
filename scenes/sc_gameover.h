#ifndef SC_GAMEOVER_H_INCLUDED
#define SC_GAMEOVER_H_INCLUDED

void sc_gameover() {
	glBindTexture(GL_TEXTURE_2D, spritesheet.name);

	text_spacingy = CELL_SIZE / 2;

	music_stop();

	render_clear();
	text_size = CELL_SIZE;
	text_spacingx = CELL_SIZE;
	text_render(text_centeredposition(languages[curr_language].too_bad), 0, languages[curr_language].too_bad);
	text_size = CELL_SIZE / 2;
	text_spacingx = CELL_SIZE / 3;
	text_render(text_centeredposition(languages[curr_language].retry), CELL_SIZE * 3, languages[curr_language].retry);
	text_render(text_centeredposition(languages[curr_language].back_title), CELL_SIZE * 4, languages[curr_language].back_title);
	text_render(0, CELL_SIZE * 6, languages[curr_language].score);
	number_render(0, CELL_SIZE * 7, SCORE_LENGTH, score);
	text_render(0, CELL_SIZE * 8, languages[curr_language].hiscore);
	number_render(0, CELL_SIZE * 9, SCORE_LENGTH, hi_score);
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