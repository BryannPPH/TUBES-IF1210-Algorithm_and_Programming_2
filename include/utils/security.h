#ifndef SECURITY_H
#define SECURITY_H

#include "boolean.h"

#define HASH_PREFIX "HASH:"
#define HASH_KEY 12345
#define ENCRYPT_KEY "GrodditSecretKey2025"
#define MAX_HASH_LENGTH 512

extern boolean hashingEnabled;
extern boolean hashingWasEverEnabled;  
extern boolean encryptionEnabled;

// Buat password jadi hashed
void security_hashPassword(char *password, char *result);

// Verify password yang diinput 
boolean security_verifyPassword(char *inputPassword, char *storedPassword);

// Melihat apakah password sudah di hash
boolean security_isPasswordHashed(char *password);

// hash semua pass
void security_hashAllPlainPasswords();

// enkripsi 
void security_encryptBuffer(char *plaintext, int length, char *ciphertext);

// dekripsi
void security_decryptBuffer(char *ciphertext, int length, char *plaintext);


void security_loadConfig(const char *folderPath);


void security_saveConfig(const char *folderPath);


void security_toggleHashing();


void security_toggleEncryption();

char *security_loadCSV_Decrypted(const char *filepath);

void security_cleanupTempDec(void);

void security_clear();

#endif