#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"

class Executor {
public:
    // Execute a parsed pipeline
    static void execute(const Pipeline& pipeline);

private:
    // Helper to execute built-in commands like 'cd' and 'exit'
    // Returns true if a builtin was executed, false otherwise.
    static bool executeBuiltin(const Command& cmd);
};

#endif // EXECUTOR_H
