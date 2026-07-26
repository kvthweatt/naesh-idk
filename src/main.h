#include "naesh.h"
int main(int argc, char **argv) {
    if (argc == 1) {
        printf("the nae shell v%s\n", NAESH_VERSION);
        return naesh_repl();
    } else {
        setup_signals();
        return builtin_source(argv);
    }
}
