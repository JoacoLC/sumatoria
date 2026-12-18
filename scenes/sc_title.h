#ifndef SC_TITLE_H_INCLUDED
#define SC_TITLE_H_INCLUDED

void sc_title() {
    music_play(MUSIC_SONG1_START);

    #ifdef ANIM_BACKGROUND
    glBindTexture(GL_TEXTURE_2D, spritesheet.name);
    #endif // ANIM_BACKGROUND

    text_spacingy = CELL_SIZE / 2;

    bool prompt_on = true;
    timer_set(TIMER_FLASHTEXT, 200);
    while (gameon) {
        events_chk();
        if (INP_P1_ANYKEY_PRESSED) {
            timer_kill(TIMER_FLASHTEXT);
            sfx_play(SFX_PAUSE, SONG_LENGTH_MS(1));
            curr_scene = &sc_game1p;
            return;
        }
        if (timers[TIMER_FLASHTEXT]) prompt_on = !prompt_on;
        render_clear();
        text_size = CELL_SIZE;
        text_spacingx = CELL_SIZE;
        text_render(languages[curr_language].title_centeredpos, CELL_SIZE / 2, languages[curr_language].title);
        text_size     = CELL_SIZE / 2;
        text_spacingx = CELL_SIZE / 3;
        if (prompt_on) { 
            text_render (
                languages[curr_language].titleprompt_centeredpos,
                CELL_SIZE * 2.5,
                languages[curr_language].title_prompt
            );
        }
        text_render(0, CELL_SIZE * 4, languages[curr_language].hiscore);
        number_render(0, CELL_SIZE * 5, SCORE_LENGTH, hi_score);
        text_render(0, CELL_SIZE * 7, languages[curr_language].subtitle);
        render();
    }
}

#endif // SC_TITLE_H_INCLUDED