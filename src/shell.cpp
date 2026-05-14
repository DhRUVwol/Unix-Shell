#include "shell.h"
#include "parser.h"
#include "executor.h"
#include <iostream>
#include <string>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

void Shell::sigchldHandler(int sig) {
    // Reap all dead child processes
    int saved_errno = errno;
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        // Doing nothing, just reaping zombies
    }
    errno = saved_errno;
}

Shell::Shell() {
    setupSignalHandlers();
}

void Shell::setupSignalHandlers() {
    // Ignore Ctrl+C and Ctrl+Z in the shell itself
    signal(SIGINT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);

    // Setup SIGCHLD handler to reap background processes
    struct sigaction sa;
    sa.sa_handler = &Shell::sigchldHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    if (sigaction(SIGCHLD, &sa, 0) == -1) {
        perror("sigaction");
    }
}

void Shell::run() {
    std::string input;
    
    while (true) {
        // Print prompt
        std::cout << "minish> ";
        std::cout.flush();

        // Read input
        if (!std::getline(std::cin, input)) {
            // EOF (Ctrl+D)
            std::cout << std::endl;
            break;
        }

        if (input.empty()) {
            continue;
        }

        // Parse input
        Pipeline pipeline = Parser::parse(input);

        // Execute pipeline
        Executor::execute(pipeline);
    }
}
