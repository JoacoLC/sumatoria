#ifndef SOUND_H_INCLUDED
#define SOUND_H_INCLUDED

#define DEFAULT_MUSIC_VOLUME -300
#define DEFAULT_SFX_VOLUME    0

#define VOLUME_MODIFY         500

void sound_init();
void music_play(uint32_t position);
void sfx_play(uint32_t position, uint32_t milliseconds);
void music_stop();

long music_volume;
bool music_setvolume(int32_t);
long music_getvolume();

long sfx_volume;
bool sfx_setvolume(int32_t);
long sfx_getvolume();

// void su_run_vm (DelayWorkspace* delay_worksp,
//                 Synth* syn,
//                 OpcodeStream* opc_stream,
//                 OperandStream* opr_stream,
//                 DelayWorskpace* last_workspace_processed
//             );



#ifdef SOINTU
    uint16_t song_patterncount = 0;
    uint16_t song_end          = 168;

    typedef SUsample sample_t;

    #define SU_SAMPLES_PER_PATTERN (SU_SAMPLES_PER_ROW * SU_CHANNEL_COUNT * SU_ROWS_PER_PATTERN)
    #define SU_LENGTH_IN_BYTES     (SU_BUFFER_LENGTH * SU_SAMPLE_SIZE)
    #define SU_PATTERN_BYTES       (SU_LENGTH_IN_BYTES / SU_LENGTH_IN_PATTERNS)
    
    #define CHANNEL_COUNT SU_CHANNEL_COUNT
    #define SAMPLE_RATE   SU_SAMPLE_RATE
    #define SAMPLE_SIZE   SU_SAMPLE_SIZE
    #define PATTERN_BYTES SU_PATTERN_BYTES
    #define BUFFER_LENGTH SU_BUFFER_LENGTH

    #define PATTERN(N) (SU_PATTERN_BYTES * N)
    
    #define SONG_LENGTH_MS(PATTERN_AMT) (SU_PATTERN_BYTES * (uint32_t)1000 * PATTERN_AMT / SU_SAMPLE_SIZE / SU_SAMPLE_RATE / SU_CHANNEL_COUNT) 
    
    #define MUSIC_SONG1_START         PATTERN(8)
    #define MUSIC_SONG1_LOOP          PATTERN(9)
    #define MUSIC_SONG1_PATTERNLENGTH 161
    
    #define SFX_PIECELOCK PATTERN(0)
    #define SFX_OPERATION PATTERN(1)
    #define SFX_MOVE      PATTERN(2)
    #define SFX_ROTATION  PATTERN(3)
    #define SFX_RAISE     PATTERN(4)
    #define SFX_GAMEOVER  PATTERN(5)
    #define SFX_PAUSE     PATTERN(6)
    #define SFX_EXPLOSION PATTERN(7)
#else
    #define CHANNEL_COUNT 2
    #define SAMPLE_RATE   48000
    #define SAMPLE_SIZE   4
    #define PATTERN_BYTES (SAMPLE_RATE * 5) / SAMPLE_SIZE
    #define BUFFER_LENGTH 6984432 * CHANNEL_COUNT

    #define PATTERN(N) (PATTERN_BYTES * N)
    #define SONG_LENGTH_MS(PATTERN_AMT) (PATTERN_BYTES * (uint32_t)1000 * PATTERN_AMT / SAMPLE_SIZE / SAMPLE_RATE / CHANNEL_COUNT) 

    #define MUSIC_SONG1_START         PATTERN(8)
    #define MUSIC_SONG1_LOOP          PATTERN(9)
    #define MUSIC_SONG1_PATTERNLENGTH 161
    
    #define SFX_PIECELOCK PATTERN(0)
    #define SFX_OPERATION PATTERN(1)
    #define SFX_MOVE      PATTERN(2)
    #define SFX_ROTATION  PATTERN(3)
    #define SFX_RAISE     PATTERN(4)
    #define SFX_GAMEOVER  PATTERN(5)
    #define SFX_PAUSE     PATTERN(6)
    #define SFX_EXPLOSION PATTERN(7)

    typedef float sample_t;
#endif // SOINTU

#endif // SOUND_H_INCLUDED