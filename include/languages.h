void language_init();

struct {
    char* ram_ok;
    char* grafix_ok;
    char* bops_ok;

    char* title_prompt;
    char* subtitle;

    char* score;
    char* hiscore;
    
    char* next;

    char* too_bad;
    char* gameover_prompt;

    char* resume;
    char* controls;
    char* graphics;
    char* sound;
    char* language;
    char* quit;

    char* music;
    char* effects;
    char* buffer;
    char* samplerate;

    char* pause;
    char* harddrop;
    char* left;
    char* right;
    char* down;
    char* flip;
    char* confirm;

    char* err_input1;
    char* err_input2;
    char* err_opengl;
} language_s;

void language_init() {
    language_s.ram_ok    = "RAM OK";
    language_s.grafix_ok = "GRAFIX OK";
    language_s.bops_ok   = "BOPS OK";

    language_s.title_prompt = "PRESS ANY KEY";
    language_s.subtitle     = "An arcade puzzle game\nabout reaching zero\n\nBy Joaquin Labanda\nCC-BY-NC-SA 2026\n";

    language_s.score   = "SCORE";
    language_s.hiscore = "HIGH SCORE";
    
    language_s.next = "NEXT";

    language_s.too_bad         = "TOO BAD";
    language_s.gameover_prompt = "UP:   RETRY\nDOWN: TITLE";

    language_s.resume   = "RESUME";
    language_s.controls = "CONTROLS";
    language_s.graphics = "GRAPHICS";
    language_s.sound    = "SOUND";
    language_s.language = "LANGUAGE";
    language_s.quit     = "QUIT";

    language_s.music      = "MUSIC";
    language_s.effects    = "SFX";
    language_s.buffer     = "BUFFER";
    language_s.samplerate = "SAMPLERATE";

    language_s.pause    = "PAUSE";
    language_s.harddrop = "HARD DROP";
    language_s.left     = "LEFT";
    language_s.right    = "RIGHT";
    language_s.down     = "DOWN";
    language_s.flip     = "FLIP";
    language_s.confirm  = "CONFIRM";

    language_s.err_input1 = "Couldn't load XInput! Your PC is PREHISTORIC.";
    language_s.err_input2 = "Couldn't get pointer to XInputGetState...";
    language_s.err_opengl = "Couldn't create an OpenGL context... :(";
}