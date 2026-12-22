#include "channel.h"
#include <signal.h>

bool exchange(Channel &ch, pid_t pid) {
    if (sem_post(ch.ready)) return false;
    while (true) {
        timespec until;
        if (clock_gettime(CLOCK_REALTIME, &until)) return false;
        until.tv_sec++;
        if (!sem_timedwait(ch.done, &until)) return true;
        if (errno == EINTR) continue;
        if (errno != ETIMEDOUT) return false;
        siginfo_t info = {};
        if (waitid(P_PID, pid, &info, WEXITED | WNOHANG | WNOWAIT))
            return false;
        if (info.si_pid) {
            errno = EPIPE;
            return false;
        }
    }
}

int run(Channel &ch, pid_t pid, bool fromFile) {
    Block &b = *ch.block;
    string line;
    int state;
    while ((state = readLine(line)) > 0) {
        if (line.empty()) {
            if (fromFile) continue;
            break;
        }
        size_t pos = 0;
        do {
            b.size = line.size() - pos;
            if (b.size > sizeof(b.data)) b.size = sizeof(b.data);
            memcpy(b.data, line.data() + pos, b.size);
            pos += b.size;
            b.last = pos == line.size();
            if (!exchange(ch, pid)) return error("exchange");
        } while (!b.last);
        if (!b.valid && !sendAll(1, "Expected uppercase\n"))
            return error("stdout");
    }
    if (state < 0) return error("stdin");
    b.stop = true;
    if (sem_post(ch.ready)) return error("stop");
    return 0;
}

int main(int argc, char *argv[]) {
    int input = -1;
    if (argc > 1) {
        input = open(argv[1], O_RDONLY);
        if (input < 0) {
            sendAll(2, string("Input file not found: ") + argv[1] + "\n");
            return error("input");
        }
    } else if (isatty(0)) {
        sendAll(1, "Enter output file name, then words (empty line or Ctrl+D to finish)\n");
    }
    int file = openOutput();
    if (file < 0) return error("output");
    string id = "";
    for (int n = getpid(); n; n /= 10) id = char('0' + n % 10) + id;
    Channel ch;
    if (!ch.openChannel("/lab3_" + id, true)) return error("channel");
    pid_t pid = fork();
    if (pid < 0) return error("fork");
    if (!pid) {
        if (dup2(file, 1) >= 0) {
            close(file);
            execl("./child", "child", ch.name.c_str(), (char *)nullptr);
        }
        _exit(error("child"));
    }
    close(file);
    if (input >= 0) {
        if (dup2(input, 0) < 0) return error("dup2");
        close(input);
    }
    int result = run(ch, pid, input >= 0);
    if (result) kill(pid, SIGTERM);
    return finish(pid) || result;
}
