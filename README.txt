For compiling the source code using makefile.
Command: make all

To remove executable files.
Command: make clean

For compiling the source code use the following commands.
---------------------------------------------------------
Command: g++ [FILENAME] -o [EXECUTABLENAME]

Example:
	client:	g++ client.cpp -o client
	server: g++ server.cpp -o server


For running the executables use the following commands.
-------------------------------------------------------
Command: ./[EXECUTABLENAME] [CONFIGFILENAME]

Example:
	client: ./client client.conf
	server: ./server server.conf