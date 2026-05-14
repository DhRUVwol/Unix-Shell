#include "parser.h"
#include <iostream>

std::vector<std::string> Parser::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::string current_token;
    bool in_single_quotes = false;
    bool in_double_quotes = false;

    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];

        if (c == '\'' && !in_double_quotes) {
            in_single_quotes = !in_single_quotes;
        } else if (c == '"' && !in_single_quotes) {
            in_double_quotes = !in_double_quotes;
        } else if (isspace(c) && !in_single_quotes && !in_double_quotes) {
            if (!current_token.empty()) {
                tokens.push_back(current_token);
                current_token.clear();
            }
        } else {
            current_token += c;
        }
    }

    if (!current_token.empty()) {
        tokens.push_back(current_token);
    }

    return tokens;
}

Pipeline Parser::parse(const std::string& input) {
    Pipeline pipeline;
    std::vector<std::string> tokens = tokenize(input);

    if (tokens.empty()) return pipeline;

    // Check for background execution
    if (tokens.back() == "&") {
        pipeline.background = true;
        tokens.pop_back();
    }

    Command current_command;
    for (size_t i = 0; i < tokens.size(); ++i) {
        const std::string& token = tokens[i];

        if (token == "|") {
            pipeline.commands.push_back(current_command);
            current_command = Command();
        } else if (token == "<") {
            if (i + 1 < tokens.size()) {
                current_command.input_file = tokens[++i];
            }
        } else if (token == ">") {
            if (i + 1 < tokens.size()) {
                current_command.output_file = tokens[++i];
                current_command.append_output = false;
            }
        } else if (token == ">>") {
            if (i + 1 < tokens.size()) {
                current_command.output_file = tokens[++i];
                current_command.append_output = true;
            }
        } else {
            current_command.args.push_back(token);
        }
    }

    if (!current_command.args.empty() || !current_command.input_file.empty() || !current_command.output_file.empty()) {
        pipeline.commands.push_back(current_command);
    }

    return pipeline;
}
