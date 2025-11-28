#include "mesinKarakter.h"

char currentChar;
boolean EOP;

static FILE *pita = NULL;
static int retval;

void startCharacter(const char *filename)
{
    if (pita != NULL && pita != stdin)
    {
        // fclose(pita);
    }

    if (filename == NULL)
    {
        pita = stdin;
    }
    else
    {
        pita = fopen(filename, "r");
        if (pita == NULL)
        {
            printf("Gabisa buka %s\n", filename);

            currentChar = MARK;
            EOP = true;
            pita = stdin;
            return;
        }
    }

    advanceCharacter();
}

void advanceCharacter()
{
    retval = fscanf(pita, "%c", &currentChar);

    if (retval == EOF)
    {
        currentChar = MARK;
    }

    EOP = (currentChar == MARK);

    if (EOP && pita != stdin)
    {
        fclose(pita);
    }
}