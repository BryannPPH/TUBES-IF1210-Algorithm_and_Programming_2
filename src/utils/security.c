#include "security.h"

#include "mesin_kata.h"
#include "string_utils.h"
#include "user.h"
#include "color.h"
#include <stdio.h>
#include "cli_parser.h"
#include <stdlib.h>
#include "boolean.h"
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#ifdef _WIN32
#else
  #include <dirent.h>
  #include <unistd.h>
  #include <sys/stat.h>
  #include <sys/types.h>
#endif

void security_cleanupTempDec(void) {
#ifdef _WIN32
#else
    DIR *d = opendir("temp");
    if (d == NULL) {
        return;
    }

    struct dirent *entry;
    char path[1024];

    while ((entry = readdir(d)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(path, sizeof(path), "temp/%s", entry->d_name);

        if (remove(path) != 0) {
            char cmd[1150];
            snprintf(cmd, sizeof(cmd), "rm -rf %s 2>/dev/null", path);
            system(cmd);
        }
    }
    closedir(d);

    rmdir("temp");
#endif
}

boolean hashingEnabled = false;
boolean hashingWasEverEnabled = false;
boolean encryptionEnabled = false;



static void intToHex(int value, char *output) {
    const char hexChars[] = "0123456789abcdef";
    output[0] = hexChars[(value >> 4) & 0x0F];
    output[1] = hexChars[value & 0x0F];
    output[2] = '\0';
}


static boolean startsWith(const char *str, const char *prefix) {
    int i = 0;
    while (prefix[i] != '\0') {
        if (str[i] != prefix[i]) return false;
        i++;
    }
    return true;
}

void security_hashPassword(char *password, char *result) {
    str_copy(result, HASH_PREFIX, MAX_HASH_LENGTH);
    int resultLen = str_length(HASH_PREFIX);
    
    int len = str_length(password);
    
    for (int i = 0; i < len && resultLen < MAX_HASH_LENGTH - 3; i++) {
        int hashValue = (password[i] * HASH_KEY + i * 17) % 256;
        
        char hexStr[3];
        intToHex(hashValue, hexStr);
        
        result[resultLen++] = hexStr[0];
        result[resultLen++] = hexStr[1];
    }
    
    result[resultLen] = '\0';
}


boolean security_verifyPassword(char *inputPassword, char *storedPassword) {
    if (security_isPasswordHashed(storedPassword)) {
        char inputHash[MAX_HASH_LENGTH];
        security_hashPassword(inputPassword, inputHash);
        
        return (str_compare(inputHash, storedPassword) == 0);
        
    } else {
        return (str_compare(inputPassword, storedPassword) == 0);
    }
}


boolean security_isPasswordHashed(char *password) {
    return startsWith(password, HASH_PREFIX);
}


void security_hashAllPlainPasswords() {
    printf(YELLOW "\n[SECURITY] Memeriksa password yang perlu di-hash...\n" RESET);
    
    int hashedCount = 0;
    
    for (int i = 0; i < MAX_USER_ID; i++) {
        if (userList[i] == NULL) continue;
        
        if (!security_isPasswordHashed(userList[i]->password)) {
            char hashedPassword[MAX_HASH_LENGTH];
            security_hashPassword(userList[i]->password, hashedPassword);
            
            str_copy(userList[i]->password, hashedPassword, PASSWORD_MAX_LENGTH);
            
            printf(GREEN "  ✓ Password user '%s' di-hash\n" RESET, userList[i]->username);
            hashedCount++;
        }
    }
    
    if (hashedCount == 0) {
        printf(GREEN "  ✓ Semua password sudah dalam bentuk hash\n" RESET);
    } else {
        printf(GREEN "\n[SECURITY] %d password berhasil di-hash\n" RESET, hashedCount);
    }
}


char security_XOR_karakter(char plaintext, int pos) {
    return plaintext ^ ENCRYPT_KEY[pos % KEY_LEN];
}

void security_XOR_buffer(char *input, int length, char *output) {
    for (int i = 0; i < length; i++) {
        output[i] = security_XOR_karakter(input[i], i);
    }
}

char *security_loadCSV_Decrypted(const char *filepath) {
    mkdir("temp", 0777);

    static char tempPath[512];
    const char *slash = strrchr(filepath, '/');
    const char *name = slash ? slash + 1 : filepath;

    snprintf(tempPath, sizeof(tempPath), "temp/%s", name);

    FILE *out = fopen(tempPath, "w");
    file_pita = fopen(filepath, "rb");
    encryptionMode = true;
    karakter_advance();
    long long pos = 0;
    while (!EOP) {
        char decryptedChar = security_XOR_karakter(karakter_current, pos++);
        fputc(decryptedChar, out);
        karakter_advance();
    }
    encryptionMode = false;
    fclose(out);
    return tempPath;
}


void security_loadConfig(const char *folderPath) {
    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s/security.csv", folderPath);
    
    karakter_start(filepath);
    if (file_pita == NULL) {
        printf(YELLOW "[SECURITY] Config tidak ditemukan, menggunakan default (OFF/OFF)\n" RESET);
        hashingEnabled = false;
        hashingWasEverEnabled = false;
        encryptionEnabled = false;
        isEncrypted = false;
        return;
    }
    
    char line[64];
    kata_setCSVMode(true);

    kata_start();
    kata_toString(kata_current, line, sizeof(line));
    if (EOP || str_compare(line, "hashingEnabled") != 0) {
        printf(RED "[ERROR] Config security tidak valid, menggunakan default (OFF/OFF)\n" RESET);
        hashingEnabled = false;
        hashingWasEverEnabled = false;
        encryptionEnabled = false;
        isEncrypted = false;
        return;
    }
    kata_advance();
    kata_toString(kata_current, line, sizeof(line));
    if (EOP || str_compare(line, "hashingEverEnabled") != 0) {
        printf(RED "[ERROR] Config security tidak valid, menggunakan default (OFF/OFF)\n" RESET);
        hashingEnabled = false;
        hashingWasEverEnabled = false;
        encryptionEnabled = false;
        isEncrypted = false;
        return;
    }
    kata_advance();
    kata_toString(kata_current, line, sizeof(line));
    if (EOP || str_compare(line, "encryptionEnabled") != 0) {
        printf(RED "[ERROR] Config security tidak valid, menggunakan default (OFF/OFF)\n" RESET);
        hashingEnabled = false;
        hashingWasEverEnabled = false;
        encryptionEnabled = false;
        isEncrypted = false;
        return;
    }

    kata_advance();
    if (EOP) {
        printf(RED "[ERROR] Config security tidak valid, menggunakan default (OFF/OFF)\n" RESET);
        hashingEnabled = false;
        hashingWasEverEnabled = false;
        encryptionEnabled = false;
        isEncrypted = false;
        return;
    }


    kata_toInteger(kata_current) ? (hashingEnabled = true) : (hashingEnabled = false);
    kata_advance();
    if (EOP) {
        printf(RED "[ERROR] Config security tidak valid, menggunakan default (OFF/OFF)\n" RESET);
        hashingEnabled = false;
        hashingWasEverEnabled = false;
        encryptionEnabled = false;
        isEncrypted = false;
        return;
    }


    kata_toInteger(kata_current) ? (hashingWasEverEnabled = true) : (hashingWasEverEnabled = false);
    kata_advance();
    kata_toInteger(kata_current) ? (encryptionEnabled = true) : (encryptionEnabled = false);
    isEncrypted = encryptionEnabled;

    
    printf(CYAN "[SECURITY] Config loaded:\n" RESET);
    printf("  - Hashing: %s\n", hashingEnabled ? GREEN "ON" RESET : RED "OFF" RESET);
    printf("  - Encryption: %s\n", encryptionEnabled ? GREEN "ON" RESET : RED "OFF" RESET);
}


void security_saveConfig(const char *folderPath) {
    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s/security.csv", folderPath);
    
    FILE *file = fopen(filepath, "w");
    if (file == NULL) {
        printf(RED "[ERROR] Tidak dapat menyimpan security config!\n" RESET);
        return;
    }
    
    fprintf(file, "hashingEnabled,hashingEverEnabled,encryptionEnabled\n");
    fprintf(file, "%d,%d,%d\n", hashingEnabled ? 1 : 0, hashingWasEverEnabled ? 1 : 0, encryptionEnabled ? 1 : 0);
    fclose(file);
}


void security_toggleHashing() {
    if (hashingEnabled) {
        if (hashingWasEverEnabled) {
            printf(RED "\n[ERROR] Password hashing tidak dapat dinonaktifkan!\n" RESET);
            printf(YELLOW "[INFO] Password sudah di-hash dan tidak bisa dikembalikan.\n\n" RESET);
        } else {
            hashingEnabled = false;
            printf(GREEN "\n[SUCCESS] Password hashing dinonaktifkan.\n\n" RESET);
        }
        
    } else {
        printf(YELLOW "\n[WARNING] Anda akan mengaktifkan password hashing.\n" RESET);
        printf(YELLOW "[INFO] Semua password akan di-hash dan tidak bisa dikembalikan.\n" RESET);
        printf("Lanjutkan? (y/n): ");
        
        char choice[10];
        cli_getInput(choice, 10);
        
        if (str_compare(choice, "y") == 0 || str_compare(choice, "Y") == 0) {
            hashingEnabled = true;
            hashingWasEverEnabled = true;
            
            security_hashAllPlainPasswords();
            
            printf(GREEN "\n[SUCCESS] Password hashing diaktifkan.\n\n" RESET);
        } else {
            printf(YELLOW "\n[CANCELLED] Password hashing tidak diaktifkan.\n\n" RESET);
        }
    }
}


void security_toggleEncryption() {
    encryptionEnabled = !encryptionEnabled;
    isEncrypted = encryptionEnabled;
    
    if (encryptionEnabled) {
        printf(GREEN "\n[SUCCESS] File encryption diaktifkan.\n" RESET);
        printf(YELLOW "[INFO] Semua file akan dienkripsi saat SAVE.\n\n" RESET);
    } else {
        printf(GREEN "\n[SUCCESS] File encryption dinonaktifkan.\n" RESET);
        printf(YELLOW "[INFO] File akan disimpan dalam format plain CSV.\n\n" RESET);
    }
}


void security_clear() {
    hashingEnabled = false;
    hashingWasEverEnabled = false;
    encryptionEnabled = false;
    isEncrypted = false;
}

