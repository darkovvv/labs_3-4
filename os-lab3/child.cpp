#include "channel.h"

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    Channel ch;
    if (!ch.openChannel(argv[1], false)) return error("channel");
    Block &b = *ch.block;
    string line;
    while (true) {
        while (sem_wait(ch.ready)) {
            if (errno != EINTR) return error("sem_wait");
        }
        if (b.stop) break;
        line.append(b.data, b.size);
        if (b.last) {
            b.valid = capital(line);
            if (b.valid && !sendAll(1, line + "\n")) return error("file");
            line.clear();
        }
        if (sem_post(ch.done)) return error("sem_post");
    }
    if (close(1)) return error("file");
    return 0;
}
