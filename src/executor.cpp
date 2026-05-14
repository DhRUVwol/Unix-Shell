#include "executor.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <cstdlib>

bool Executor::executeBuiltin(const Command& cmd) {
    if (cmd.args.empty()) return false;

    if (cmd.args[0] == "cd") {
        if (cmd.args.size() < 2) {
            std::cerr << "cd: expected argument" << std::endl;
        } else {
            if (chdir(cmd.args[1].c_str()) != 0) {
                perror("cd");
            }
        }
        return true;
    } else if (cmd.args[0] == "exit") {
        exit(0);
    }
    return false;
}

void Executor::execute(const Pipeline& pipeline) {
    if (pipeline.commands.empty()) return;

    // If there is only one command, and it's a builtin, execute it directly in the parent process
    if (pipeline.commands.size() == 1 && executeBuiltin(pipeline.commands[0])) {
        return;
    }

    int num_commands = pipeline.commands.size();
    int prev_pipe[2] = {-1, -1};
    int curr_pipe[2] = {-1, -1};

    std::vector<pid_t> children;

    for (int i = 0; i < num_commands; ++i) {
        const Command& cmd = pipeline.commands[i];

        // Create a pipe for all but the last command
        if (i < num_commands - 1) {
            if (pipe(curr_pipe) < 0) {
                perror("pipe");
                return;
            }
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return;
        }

        if (pid == 0) {
            // Child process
            
            // Restore default signal handling in child process
            signal(SIGINT, SIG_DFL);
            signal(SIGTSTP, SIG_DFL);
            signal(SIGCHLD, SIG_DFL);

            // Handle input from previous pipe
            if (prev_pipe[0] != -1) {
                dup2(prev_pipe[0], STDIN_FILENO);
                close(prev_pipe[0]);
                close(prev_pipe[1]);
            }

            // Handle output to next pipe
            if (i < num_commands - 1) {
                close(curr_pipe[0]); // Child doesn't read from current pipe
                dup2(curr_pipe[1], STDOUT_FILENO);
                close(curr_pipe[1]);
            }

            // Handle File Redirections (overrides pipes if both exist)
            if (!cmd.input_file.empty()) {
                int fd_in = open(cmd.input_file.c_str(), O_RDONLY);
                if (fd_in < 0) {
                    perror("open input");
                    exit(1);
                }
                dup2(fd_in, STDIN_FILENO);
                close(fd_in);
            }

            if (!cmd.output_file.empty()) {
                int flags = O_WRONLY | O_CREAT;
                flags |= (cmd.append_output ? O_APPEND : O_TRUNC);
                int fd_out = open(cmd.output_file.c_str(), flags, 0644);
                if (fd_out < 0) {
                    perror("open output");
                    exit(1);
                }
                dup2(fd_out, STDOUT_FILENO);
                close(fd_out);
            }

            // Prepare arguments for execvp
            std::vector<char*> args_ptrs;
            for (const auto& arg : cmd.args) {
                args_ptrs.push_back(const_cast<char*>(arg.c_str()));
            }
            args_ptrs.push_back(nullptr);

            // Execute
            if (!cmd.args.empty()) {
                execvp(args_ptrs[0], args_ptrs.data());
                perror("execvp");
                exit(1);
            } else {
                exit(0);
            }
        } else {
            // Parent process
            children.push_back(pid);

            // Close the previous pipe as it is no longer needed in parent
            if (prev_pipe[0] != -1) {
                close(prev_pipe[0]);
                close(prev_pipe[1]);
            }

            // Move current pipe to previous pipe
            if (i < num_commands - 1) {
                prev_pipe[0] = curr_pipe[0];
                prev_pipe[1] = curr_pipe[1];
            }
        }
    }

    // Wait for all child processes if not running in background
    if (!pipeline.background) {
        for (pid_t pid : children) {
            int status;
            waitpid(pid, &status, 0);
        }
    } else {
        std::cout << "[Background] Started " << children.size() << " jobs" << std::endl;
    }
}
