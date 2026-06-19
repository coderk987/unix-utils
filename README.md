# Unix Utilties

This project is an attempt to clone some of the common unix utilities to learn and simulate system calls

1. cat: uses the open, read and close syscalls => has the -n and -b arguments
2. ls: uses the opendir, readdir, closedir and stat syscalls => has the -a, -l and -al arguments
3. xargs: uses the fork and execvp syscalls => works like the standard xargs
4. pingpong: uses the pipe, read and write syscalls => doesnt use any arguments

To run the following codes on your own machine:

For C files:
1. gcc "<file_name>.c" -o "command_name"
2. ./command_name

For C++ files:
1. g++ "<file_name>.c" -o "command_name"
2. ./command_name