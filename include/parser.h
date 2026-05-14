#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

struct Command {
    std::vector<std::string> args;
    std::string input_file;
    std::string output_file;
    bool append_output = false;
};

struct Pipeline {
    std::vector<Command> commands;
    bool background = false;
};

class Parser {
public:
    static Pipeline parse(const std::string& input);
    
private:
    static std::vector<std::string> tokenize(const std::string& input);
};

#endif // PARSER_H
