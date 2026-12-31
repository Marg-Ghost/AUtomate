#include <iostream>
#include <termio.h>
#include <unistd.h>

struct termios orig_termios;

int main() {
    // Holen der aktuellen Terminal-Einstellungen
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) {
        return 1;
    }

    // Kopie erstellen und in den Raw-Modus versetzen
    struct termios raw_termios = orig_termios;
    cfmakeraw(&raw_termios);

    // Anwenden der Raw-Einstellungen
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw_termios) == -1) {
        return 1;
    }

    printf("Drücke eine Taste (Raw Mode aktiviert). Beende mit 'q'.\n");

    char c;
    while (true) {
        // Lesen eines einzelnen Charakters ohne Zeilenumbruch
        if (read(STDIN_FILENO, &c, 1) > 0) {
            if (c == 'q') break;
            std::cout << "Eingabe: " << c << std::endl;
        }
    }

    // Terminal wieder in den ursprünglichen Modus zurücksetzen
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    printf("Zurück zum Standard-Modus.\n");

    return 0;
}