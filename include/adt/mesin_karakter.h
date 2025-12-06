#ifndef MESINKARAKTER_H
#define MESINKARAKTER_H

#include <stdio.h>
#include "boolean.h"

#define MARK ';'
#define COMMA ','
#define SPACE ' '
#define TAB '\t'
#define NEWLINE '\n'
#define ENDSTRING '\0'

extern char karakter_current;

extern boolean EOP;

extern FILE *file_pita;

extern boolean isEncrypted;

extern boolean encryptionMode;

/**
 * @brief Memulai pembacaan pita karakter dari berkas tertentu.
 * @param file_name Nama file sumber, atau NULL untuk stdin.
 */
void karakter_start(const char *file_name);

/**
 * @brief Maju ke karakter berikutnya di pita.
 */
void karakter_advance();

/**
 * @brief Mengecek apakah karakter termasuk blank (spasi, tab, newline).
 * @param c Karakter yang akan diperiksa.
 * @return true bila blank, false sebaliknya.
 */
boolean karakter_isBlank(char c);

/**
 * @brief Mengecek apakah karakter termasuk delimiter CSV.
 * @param c Karakter yang akan diperiksa.
 * @return true bila delimiter, false sebaliknya.
 */
boolean karakter_isDelimiter(char c);

void karakter_start(const char *filename);
void karakter_startBuffer(const char *buffer);


#endif
