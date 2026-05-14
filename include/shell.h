#ifndef SHELL_H
#define SHELL_H

class Shell {
public:
    Shell();
    void run();

private:
    void setupSignalHandlers();
    static void sigchldHandler(int sig);
};

#endif // SHELL_H
