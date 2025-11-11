#include <iostream>
#include <thread>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstring>

//const int PORT = 1234;
//const char* SERVER_IP = "127.0.0.1";
using namespace std;

string server_ip = "";
int server_port = -1;
bool exit_val = false;

void ReadClientConfigFile(char *FileName[])
{
	std::ifstream cFile(FileName[1]);
    if (cFile.is_open())
    {
        std::string line;
        while(getline(cFile, line))
       {
            /*line.erase(std::remove_if(line.begin(), line.end(), isspace),
                                 line.end());*/
            if( line.empty() || line[0] == '#' )
            {
                continue;
            }
            int delimiterPos = line.find("=");
            string name = line.substr(0, delimiterPos);
            string value = line.substr(delimiterPos + 1);
			if ( name == "SERVER_IP")
				server_ip = value;
			else if (name == "SERVER_PORT")
				server_port = stoi(value);
            std::cout << name << " " << value << '\n';
        }
    }
    else 
    {
        std::cerr << "Couldn't open config file for reading.\n";
    }
}

/*
void send_data(int sockfd) 
{
    while (true) 
	{
        std::string message;
        std::cout << "Enter message to send: ";
        std::getline(std::cin, message);
        
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(server_port);
		//SERVER_IP = server_ip.c_str();
        //inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
		
		server_addr.sin_addr.s_addr = inet_addr(server_ip.c_str());
        
        int ret = sendto(sockfd, message.c_str(), message.size() + 1, 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
		if (ret < 0) 
		{
			std::cerr << "Error sending data" << std::endl;
		}
		
		size_t pos = message.find(" ");
		string inp_test = message.substr(0, pos);
		
		if (strcasecmp(inp_test.c_str(),"BYE") == 0)
		{
			//cout<< "BYE from client : exit (send)" << endl;
			//exit(0);
			exit_val = true;
			break;
		}
    }
}
*/

void receive_data(int sockfd) 
{
    while (true) 
	{
		std::string message;
        std::cout << "[Request ] ";
        std::getline(std::cin, message);
        
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(server_port);
		
		server_addr.sin_addr.s_addr = inet_addr(server_ip.c_str());
        
        int ret = sendto(sockfd, message.c_str(), message.size() + 1, 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
		if (ret < 0) 
		{
			std::cerr << "Error sending data" << std::endl;
		}
		
        char buffer[1024];
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
		memset(buffer, 0, sizeof(buffer));
        recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&client_addr, &client_len);
        std::cout << "[Response] " << buffer << "\n"<< endl;
		
		
		if (buffer[0] != '\0')
		{
			string str="";
			string space_delimiter = " ";
			vector<string> splitmsg;
			
			for (int i=0; i<sizeof(buffer); i++)
			{
				if (buffer[i]  != '\0')
				{				
					str+= buffer[i];
				}
			}
			
			string input_str = str.substr(0, str.size());	//need to update
			
			//cout<<input_str<<endl;
		
			size_t pos = 0;
			string delim = " ";
			while ((pos=input_str.find(delim)) != std::string::npos)
			{
				splitmsg.push_back(input_str.substr(0, pos));
				input_str.erase(0,pos+delim.length());
			}

			splitmsg.push_back(input_str);
			
			//cout<<splitmsg[0]<<endl;
			
			if (splitmsg.size() !=0 )
			{
				if (strcasecmp(splitmsg[1].c_str(),"BYE") == 0)
				{
					//cout<< "BYE from client : exit (receive)" << endl;
					//exit(0);
					break;
				}
			}
		}
		
    }
}

int main(int argc, char *argv[]) 
{
	if (argc < 2)
	{
		cout<<"Please enter correct number of arguments";
		return 0;
	}
	else
	{
		ReadClientConfigFile(argv);
		
		int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
		
		//std::thread send_thread(send_data, sockfd);
		std::thread receive_thread(receive_data, sockfd);
		
		//send_thread.join();
		receive_thread.join();
		
		//cout<<"closed threads" <<endl;
		close(sockfd);
	}
    return 0;
}
