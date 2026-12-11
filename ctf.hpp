// header library: capture the flag
/// processes positional arguments first. Once the first flag appears, the tool will interpret every following argument as flag and parameters


#pragma once
#include <string>
#include <vector>
#include <optional>
#include <filesystem>


struct structured_arg{
    bool is_flag = false;
    std::string flag;
    std::string content;
};

/// This is the IMPORTANT STRUCT!
// args and flags struct = the main return product
////////////////////////////////////////////
struct flag_content{
    std::vector<std::string> v;
    bool no_args = false;
    bool valid = true;
    bool version = false;
    bool help = false;
    std::vector<structured_arg> arg_lst;

    void process_loop();
    std::string dump_args();
    int num_of_args();
    int num_of_flags();
    void find_common_flags();
    bool flag_exists(std::string);
    std::optional<std::string> fetch_flag_content(std::string);
    int fetch_flag_int(std::string);
    std::optional<std::filesystem::path> fetch_flag_path(std::string);
    std::optional<std::string> flag_content::fetch_arg_path(int);
};
//////////////////////////////////////////////

structured_arg make_arg(bool is_flg, std::string flg, std::string cont) {
    return structured_arg{is_flg, flg, cont};
}

/// way to access the number of args and flags easily
// get the number of args as an int
inline int flag_content::num_of_args() {
    int result = 0;
    for (const structured_arg& entry : this->arg_lst) {
        if (!entry.is_flag) {result++;}
    }
    return result;
}
// get the number of flags as an int
inline int flag_content::num_of_flags() {
    int result = 0;
    for (const structured_arg& entry : this->arg_lst) {
        if (entry.is_flag) {result++;}
    }
    return result;
}

/// for debugging
// returns a formatted string ready for printing that contains all the args and flags
inline std::string flag_content::dump_args() {
    std::string result_string = "";
    std::vector<structured_arg> vec = this->arg_lst;
    result_string += "Found the following arguments:\n";
    for (int i = 0; i < this->arg_lst.size(); i++) {
        if (!vec[i].is_flag) {
            std::string position = std::to_string(i);
            result_string += "Positional Arg No. " + position + ": " + vec[i].content + "\n";
        } else {
            result_string += "Flag " + vec[i].flag + ": " + vec[i].content + "\n";
        }
    }
    if (this->help) {
        result_string += "Found a help-flag\n";
    }
    if (this->version) {
        result_string += "Found a version-flag\n";
    }
    return result_string;
}

/// The main process loop for transforming the initial args into a vector of structured arg objects
// Interprets everything before the first flag as a positional arg. Then processes flags
inline void flag_content::process_loop() {
    // Initial setup
    // this function can end at any time, leaving the struct in its configuration until that point
    if (this->v.size() < 1) {
        this->no_args = true;
        return;
    }
    int initial_length = this->v.size();
    int current_idx = 0;
    // find args that preceed the flags
    bool found_flag = false;
    while (!found_flag) {
        // end the function if there are no more args to process
        if (current_idx >= initial_length) {
            return;
        }
        // load the current arg and see if its a flag
        std::string current = this->v[current_idx];
        if (current[0] == '-') {
            found_flag = true;
            continue;
        }
        // turn into a structured arg
        auto new_arg = make_arg(false, "", current);
        this->arg_lst.push_back(new_arg);
        current_idx++;
    }
    // positional done
    // process flags
    while (current_idx < initial_length) {
        // collect the flag content and verify it is a flag
        std::string current_flag = this->v[current_idx];
        if (current_flag[0] != '-') {
            // if something that is expected to be a flag does not start with a -, the indexi is advanced but the valid field is set to false.
            current_idx++;
            this->valid = false;
            continue;
        }
        // see if it contains a parameter
        std::string current_content = "";
        if (current_idx + 1 < initial_length) {
            if (this->v[current_idx + 1][0] != '-') {
                current_content = this->v[current_idx + 1];
                current_idx++;
            }
        }
        // assemble the structured arg entry
        auto new_arg = make_arg(true, current_flag, current_content);
        this->arg_lst.push_back(new_arg);
        current_idx++;
    }
    return;
}

// this fills the help and version fields
inline void flag_content::find_common_flags() {
    if (this->num_of_flags() < 1) {
        return;
    }
    std::vector<structured_arg> vec = this->arg_lst;
    for (const structured_arg& arg : vec) {
        if (arg.flag == "-h" || arg.flag == "--help") {
            this->help = true;
            continue;
        }
        if (arg.flag == "-v" || arg.flag == "--version") {
            this->version = true;
            continue;
        }
    }

}

// Main entry point for processing cli arguments
flag_content process_cli_arguments(int length, char *ptrs[]) {
    // transform into a vector of strings
    std::vector<std::string> arg_vector;
    for (int i = 1; i < length; i++) {
        std::string s = ptrs[i];
        arg_vector.push_back(s);
    }
    //make the flag_content object that gets passed around.
    flag_content result{arg_vector};
    // main positional arg processing loop
    result.process_loop();
    result.find_common_flags();

    return result;
}


// test if a flag exists. search for the exact flag name including -
inline bool flag_content::flag_exists(std::string q) {
    bool exists = false;
    std::vector<structured_arg> vec = this->arg_lst;
    for (const structured_arg& arg : vec) {
        if (arg.flag == q) {
            exists = true;
        }
    }
    return exists;
}


// return the content of a specific flag. search for the exact flag name including -
// returns an optional, needs to be checked and accessed via .value()
inline std::optional<std::string> flag_content::fetch_flag_content(std::string q) {
    std::optional<std::string> res;
    if (!this->flag_exists(q)) {
        res = std::nullopt;
        return res;
    }
    std::vector<structured_arg> vec = this->arg_lst;
    for (const structured_arg& arg : vec) {
        if (arg.flag == q) {
            res = arg.content;
        }
    }
    return res;
}

// Return a specific flag as integer
// WILL EXPLODE IF ITS NOT A NUMBER!
inline int flag_content::fetch_flag_int(std::string q) {
    auto s = this->fetch_flag_content(q);
    int i = std::stoi(s.value());
    return i;
}

// return a filesystem::path from a flag
// will return an optional. check and access via .value()
inline std::optional<std::filesystem::path> flag_content::fetch_flag_path(std::string q) {
    std::optional<std::filesystem::path> res;
    auto s = this->fetch_flag_content(q);
    if (!s.has_value()) {
        res = std::nullopt;
        return res;
    }
    if (!std::filesystem::exists(s.value())) {
        res = std::nullopt;
        return res;
    }
    res = std::filesystem::path(s.value());
    return res;
}

// fetch arg of a specific number
// returns an optional, check and access via .value()
inline std::optional<std::string> flag_content::fetch_arg_path(int idx) {
    std::optional<std::string> res;
    if (this->num_of_args() < idx) {
        res = std::nullopt;
        return res;
    }
    std::string arg = this->arg_lst[idx];
    if (!std::filesystem::exists(arg)) {
        res = std::nullopt;
        return res;
    }
    res = std::filesystem::path(arg);
    return res;
}