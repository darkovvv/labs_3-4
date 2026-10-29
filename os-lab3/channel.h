#pragma once
#include "common.h"
#include <semaphore.h>
#include <sys/mman.h>
#include <time.h>

struct Block {
    char data[4096];
    size_t size;
    bool last, stop, valid;
};

struct Channel {
    string name;
    Block *block = nullptr;
    sem_t *ready = SEM_FAILED, *done = SEM_FAILED;
    bool owner = false, created = false;

    bool openChannel(string id, bool create) {
        name = id;
        owner = create;
        int flags = create ? O_CREAT | O_EXCL : 0;
        int fd = shm_open(name.c_str(), O_RDWR | flags, 0600);
        if (fd < 0) return false;
        created = create;
        if (create && ftruncate(fd, sizeof(Block))) {
            close(fd);
            return false;
        }
        void *p = mmap(nullptr, sizeof(Block), PROT_READ | PROT_WRITE,
                       MAP_SHARED, fd, 0);
        close(fd);
        if (p == MAP_FAILED) return false;
        block = (Block *)p;
        ready = sem_open((name + "_in").c_str(), flags, 0600, 0);
        if (ready == SEM_FAILED) return false;
        done = sem_open((name + "_out").c_str(), flags, 0600, 0);
        return done != SEM_FAILED;
    }

    ~Channel() {
        if (block) munmap(block, sizeof(Block));
        if (ready != SEM_FAILED) {
            sem_close(ready);
            if (owner) sem_unlink((name + "_in").c_str());
        }
        if (done != SEM_FAILED) {
            sem_close(done);
            if (owner) sem_unlink((name + "_out").c_str());
        }
        if (created) shm_unlink(name.c_str());
    }
};
