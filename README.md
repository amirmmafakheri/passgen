# PassGen 🔑

A secure, lightweight command-line password generator written in C.

---

## Features

- **Cryptographically Secure:** Uses `/dev/urandom` instead of pseudo-random generators (`rand()`).
- **Guaranteed Diversity:** Ensures every generated password contains at least one lowercase letter, uppercase letter, digit, and special character.
- **Unbiased Distribution:** Eliminates modulo bias using rejection sampling.
- **Randomized Layout:** Applies the Fisher-Yates shuffle to avoid predictable character placement.

---

## Usage

### Build
On Linux / macOS:
```bash
gcc passgen.c -o passgen
Run
Bash
./passgen <length>
Example:

Bash
./passgen 16
Output:

k9#mP2$xY7@wQ!eS
Requirements
POSIX-compliant OS (Linux, macOS, BSD) with access to /dev/urandom.

Minimum requested password length: 4 characters.

License
MIT License
