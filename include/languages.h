float text_centeredposition(char*);
void  init_centeredpositions();

typedef struct { // Contains all of the strings needed in a language.
    char* ram_ok;
    char* grafix_ok;
    char* bops_ok;

    char* title;
    float title_centeredpos;
    char* title_prompt;
    float titleprompt_centeredpos;
    char* subtitle;

    char* score;
    char* hiscore;
    
    char* next;
    float next_centeredpos;

    char* too_bad;
    float toobad_centeredpos;
    char* retry;
    float retry_centeredpos;
    char* back_title;
    float backtitle_centeredpos;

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

    char* english;
    char* espanol;

    char* err_input1;
    char* err_input2;
    char* err_opengl;
} language_t;

enum language_e {
    ENGLISH = 0,
    ESPANOL,
    LANGUAGES_AMT
};

language_t languages[LANGUAGES_AMT] = {
    { // ENGLISH
        .title     = "SUMATORIA",
        .ram_ok    = "RAM OK",
        .grafix_ok = "GRAFIX OK",
        .bops_ok   = "BOPS OK",

        .title_prompt = "PRESS ANY KEY",
        .subtitle     = "An arcade puzzle game\nabout reaching zero\n\nBy Joaquin Labanda\nCC-BY-NC-SA 2026\n",

        .score   = "SCORE",
        .hiscore = "HIGH SCORE",
        
        .next = "NEXT",

        .too_bad    = "TOO BAD",
        .retry      = "UP - RETRY",
        .back_title = "DOWN - TITLE",

        .resume   = "RESUME",
        .controls = "CONTROLS",
        .graphics = "GRAPHICS",
        .sound    = "SOUND",
        .language = "LANGUAGE",
        .quit     = "QUIT",

        .music      = "MUSIC",
        .effects    = "SFX",
        .buffer     = "BUFFER",
        .samplerate = "SAMPLERATE",

        .pause    = "PAUSE",
        .harddrop = "HARD DROP",
        .left     = "LEFT",
        .right    = "RIGHT",
        .down     = "DOWN",
        .flip     = "FLIP",
        .confirm  = "CONFIRM",

        .english = "ENGLISH",
        .espanol = "ESPANOL",

        .err_input1 = "Couldn't load XInput! Your PC is PREHISTORIC.",
        .err_input2 = "Couldn't get pointer to XInputGetState...",
        .err_opengl = "Couldn't create an OpenGL context... :("
    },
    {
        .title     = "SUMATORIA",
        .ram_ok    = "RAM OK",
        .grafix_ok = "GRAFICAZOS OK",
        .bops_ok   = "TEMONES OK",

        .title_prompt = "APRETA CUALQUIER TECLA",
        .subtitle     = "Un juego arcade de puzzles\nsobre llegar a cero\n\nPor Joaquin Labanda\nCC-BY-NC-SA 2026\n",

        .score   = "PUNTUACION",
        .hiscore = "MEJOR PUNTUACION",
        
        .next = "PROXIMA",

        .too_bad    = "QUE MAL",
        .retry      = "ARRIBA - REINTENTAR",
        .back_title = "ABAJO - INICIO",

        .resume   = "CONTINUAR",
        .controls = "CONTROLES",
        .graphics = "GRAFICOS",
        .sound    = "SONIDO",
        .language = "IDIOMA",
        .quit     = "SALIR",

        .music      = "MUSICA",
        .effects    = "EFECTOS",
        .buffer     = "BUFER",
        .samplerate = "SAMPLERATE",

        .pause    = "PAUSA",
        .harddrop = "HARD DROP",
        .left     = "IZQUIERDA",
        .right    = "DERECHA",
        .down     = "ABAJO",
        .flip     = "VOLTEAR",
        .confirm  = "CONFIRMAR",

        .english = "ENGLISH",
        .espanol = "ESPANOL",

        .err_input1 = "¡No se pudo cargar XInput! Tu PC es PREHISTÓRICA.",
        .err_input2 = "No se pudo obtener un puntero a XInputGetState...",
        .err_opengl = "No se pudo crear un contexto de OpenGL... :("
    }
};

int8_t curr_language = 0;

#define language_change(lang) curr_language = lang