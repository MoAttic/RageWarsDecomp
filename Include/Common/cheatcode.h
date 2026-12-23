#ifndef COMMON_CHEATCODE_H
#define COMMON_CHEATCODE_H
#include "types.h"
struct CheatCode;
/**
 * @behavior Describes one cheat code with a pointer to its code sequence, its flags and the sound played when it is entered.
 */
struct CheatCode {
    u8 *code;
    s32 reservedWord;
    s32 flags;
    s32 sound;
};

struct MenuPointerEntry;
/**
 * @behavior Holds one menu table entry made of a pointer followed by three padding words.
 */
struct MenuPointerEntry {
    void *ptr;
    s32 pad[3];
};

typedef signed int ( *MenuChoiceEventHandler)(void *, signed int, signed int, signed int, signed int);


struct CheatMenuInputView;
/**
 * @behavior Views the cheat menu state and the input word that the cheat entry handler reads.
 */
struct CheatMenuInputView {
    s16 state;
    char pad2[0x1E];
    s32 input;
};

extern int g_persistedOptionUnlockFlags[];


/**
 * @behavior Holds the header of an encoded text entry editor with a value, a blink timer and a count, followed by the text table.
 */
struct EncodedTextEntry {
    s32 value;
    f32 timer; /* blink period timer of the spinner, cleared by the digit editors */
    s32 count;
    /* The following table starts with the 24 byte g_encodedCheatCode buffer. */
    u8 text[0];
};

struct MenuPointerEntry;
typedef struct MenuPointerEntry MenuPointerEntry;



struct CheatCode;
typedef struct CheatCode CheatCode;

extern void Preview_DrawMenuModelItem_Setupresults(char *);

struct CheatMenuInputView;
typedef struct CheatMenuInputView CheatMenuInputView;
#endif
