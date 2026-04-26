Simple command line tool to automatically create a compiled version of your c++ code.

I am not responsible for any wrong use or unintended use of this code. I am also not responsible for anything that this code does. Use it at your own risk.

If you want to install this, for some unkown reason, simply download the source code, compile it with g++ and add it to /usr/local/bin folder, making sure its named "cppompiler" with *no* file extensions.
Then, you will be able to call it from a command line with "cppompiler".
If you only use the "cppompiler" command, it will show you a simple welcoming message and the usable commands.

If you want to set the paths using the program itself, call "cppompiler --set \[PATH\]".
If you want to add more g++ flags to your command, please, do so while setting your path with "cppompiler --set \[PATH\] --appendFlags \[FLAGS\]".
If you want to compile the code with the path and flags already set, simply use "cppompiler --compile" or "cppompiler -c".

You can also manually create the desired configurations for this if you want. Just create a "cppompiler.txt" file on your work directory. There, use the following syntax:

1st Line: PATH \[PATH\]
2nd Line: FLAGS \[FLAGS\]