//// This program does not do anything. Use the ctf.hpp header as a drop in to parse args and flags
// testing suite for the library

#include <iostream>
#include <string>
#include <vector>

#include "ctf.hpp"


int main(int argc, char *argv[]) {

    // Just for testing, does not actually do anything.

    auto args = process_cli_arguments(argc, argv);

    std::cout << "Length of the arg list: " << args.arg_lst.size() << "\n";

    std::string arg_dump = args.dump_args();
    std::cout << "Dumping arg content:\n" << arg_dump << "\n";

    std::cout << "Number of args:\n" << args.num_of_args() << "\n";
    std::cout << "Number of flags:\n" << args.num_of_flags() << "\n";

    if (args.flag_exists("--content")) {
        std::cout << "Content of content: " << args.fetch_flag_content("--content").value() << "\n";
    }

    if (args.flag_exists("--num")) {
        std::cout << "Content of int: " << args.fetch_flag_int("--num") << "\n";
    }

    if (args.flag_exists("--path")) {
        std::cout << "Content of path: " << args.fetch_flag_path("--path").value() << "\n";
    }

    return 0;
}