#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>

const char *LOWER   = "abcdefghijklmnopqrstuvwxyz";
const char *UPPER   = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *DIGITS  = "0123456789";
const char *SYMBOLS = "!@#$%^&*";

// Secure random uint32 reader using /dev/urandom
static uint32_t get_secure_random(int urandom_fd) {
    uint32_t val;
    if (read(urandom_fd, &val, sizeof(val)) != sizeof(val)) {
        fprintf(stderr, "Failed to read secure random data\n");
        close(urandom_fd);
        exit(1);
    }
    return val;
}

// Generate an unbiased random number in range [0, max - 1]
static uint32_t get_random_range(int urandom_fd, uint32_t max) {
    uint32_t threshold = (UINT32_MAX - max + 1) % max;
    uint32_t r;
    do {
        r = get_secure_random(urandom_fd);
    } while (r < threshold); // Avoid modulo bias

    return r % max;
}

// Fisher-Yates shuffle algorithm to randomize character positions
static void shuffle_string(char *str, int length, int urandom_fd) {
    for (int i = length - 1; i > 0; i--) {
        uint32_t j = get_random_range(urandom_fd, i + 1);
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <length>\n", argv[0]);
        return 1;
    }

    int length = atoi(argv[1]);
    
    // Minimum length check to guarantee all 4 categories
    if (length < 4) {
        fprintf(stderr, "Error: Password length must be at least 4 to cover all character types.\n");
        return 1;
    }

    // Open /dev/urandom for crypto-secure randomness
    int urandom_fd = open("/dev/urandom", O_RDONLY);
    if (urandom_fd < 0) {
        perror("Failed to open /dev/urandom");
        return 1;
    }

    // Build complete pool
    size_t pool_len = strlen(LOWER) + strlen(UPPER) + strlen(DIGITS) + strlen(SYMBOLS);
    char *pool = malloc(pool_len + 1);
    if (!pool) {
        fprintf(stderr, "Memory allocation failed\n");
        close(urandom_fd);
        return 1;
    }
    strcpy(pool, LOWER);
    strcat(pool, UPPER);
    strcat(pool, DIGITS);
    strcat(pool, SYMBOLS);

    char *password = malloc(length + 1);
    if (!password) {
        fprintf(stderr, "Memory allocation failed\n");
        free(pool);
        close(urandom_fd);
        return 1;
    }

    // 1. Guarantee at least one character from each set
    password[0] = LOWER[get_random_range(urandom_fd, strlen(LOWER))];
    password[1] = UPPER[get_random_range(urandom_fd, strlen(UPPER))];
    password[2] = DIGITS[get_random_range(urandom_fd, strlen(DIGITS))];
    password[3] = SYMBOLS[get_random_range(urandom_fd, strlen(SYMBOLS))];

    // 2. Fill the rest of the password from full pool
    for (int i = 4; i < length; i++) {
        password[i] = pool[get_random_range(urandom_fd, pool_len)];
    }

    // 3. Shuffle so guaranteed types aren't always in first 4 positions
    shuffle_string(password, length, urandom_fd);

    password[length] = '\0';
    printf("%s\n", password);

    // Cleanup
    free(pool);
    free(password);
    close(urandom_fd);

    return 0;
}

