#include <iostream>
#include <cstdio>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <filesystem>
#include <sstream>
#include <fstream>
#include <sys/mman.h>
#include <fcntl.h>
#include <thread>
#include <map>
#include <mutex>

namespace fs = std::filesystem;
using namespace std;

int udp_port = -1;

struct CVAR
{
	bool area_ready;
	bool vol_ready;
	bool wgt_ready;
	bool temp_ready;
	bool start;
	int error_code;
};

struct THREADARGS
{
	char buffer[1024];
	int sockfd;
	struct sockaddr_in client;
	socklen_t clientLen;
	CVAR temp;
};

map <string, CVAR> mclient;
std::mutex map_lock;

void ReadServerConfigFile(char *FileName[])
{
	string sentence;
    ifstream input(FileName[1]);
    if (input.is_open())
    {
        while(getline(input, sentence))
        {
            if( sentence.empty() || sentence[0] == '#' )
            {
                continue;
            }
            int npos = sentence.find("=");
            string port = sentence.substr(0, npos);
            string number = sentence.substr(npos + 1);
			
			if (port == "UDP_PORT")
				udp_port = stoi(number);
            
        }
    }
    else 
    {
        cout << "Config file opening error\n";
    }

}

int validatenumber(string str)
{
	int size = str.length();
	bool valid = true;
	for (int i=0; i<size; i++)
	{
		if (i==0)
		{
			if (!(str[i] == '-' || str[i] == '.' || str[i] == '+' || (str[i] >= '0' && str[i] <= '9')))
			{
				valid = false;
				break;
			}
		}
		else if (i == size-1)
		{
			if (!(str[i] >= '0' && str[i] <= '9'))
			{
				valid = false;
				break;
			}
		}
		else
		{
			if (!(str[i] == '.' || (str[i] >= '0' && str[i] <= '9')))
			{
				valid = false;
				break;
			}
		}
	}
	
	if(valid == false)
		return 500;
	else
		return 1;
}
int areasubcommands(vector<string> splitmsg)
{
	if ((strcasecmp(splitmsg[0].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRFT") == 0))
	{
		if (splitmsg.size() == 3)
		{
			if ((strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0))
			{
				return validatenumber(splitmsg[2]);
			}
			else if ((strcasecmp(splitmsg[1].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0) ||
					  (strcasecmp(splitmsg[1].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[1].c_str(),"PND") == 0) || (strcasecmp(splitmsg[1].c_str(),"CART") == 0) ||
					  (strcasecmp(splitmsg[1].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[1].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[1].c_str(),"KELV") == 0))
			{
				return 504;
			}
		}
		else
		{
			return 501;
		}
	}
	else if ((strcasecmp(splitmsg[0].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[0].c_str(),"CUBM") == 0) ||
				  (strcasecmp(splitmsg[0].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[0].c_str(),"PND") == 0) || (strcasecmp(splitmsg[0].c_str(),"CART") == 0) ||
				  (strcasecmp(splitmsg[0].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[0].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[0].c_str(),"KELV") == 0))
	{
		return 504;
	}
	
	return 0;
}

int volsubcommands(vector<string> splitmsg)
{
	if ((strcasecmp(splitmsg[0].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[0].c_str(),"CUBM") == 0))
	{
		if (splitmsg.size() == 3)
		{
			if ((strcasecmp(splitmsg[1].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0))
			{
				return validatenumber(splitmsg[2]);
			}
			else if ((strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0)||
					(strcasecmp(splitmsg[1].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[1].c_str(),"PND") == 0) || (strcasecmp(splitmsg[1].c_str(),"CART") == 0) ||
					(strcasecmp(splitmsg[1].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[1].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[1].c_str(),"KELV") == 0))
			{
				return 504;
			}
		}
		else
		{
			return 501;
		}
	}
	else if ((strcasecmp(splitmsg[0].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRFT") == 0)||
			(strcasecmp(splitmsg[0].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[0].c_str(),"PND") == 0) || (strcasecmp(splitmsg[0].c_str(),"CART") == 0) ||
			(strcasecmp(splitmsg[0].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[0].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[0].c_str(),"KELV") == 0))
	{
		return 504;
	}
	
	return 0;
}

int wgtsubcommands(vector<string> splitmsg)
{
	
		if ((strcasecmp(splitmsg[0].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[0].c_str(),"PND") == 0) || (strcasecmp(splitmsg[0].c_str(),"CART") == 0))
		{
			if (splitmsg.size() == 3)
			{
				if ((strcasecmp(splitmsg[1].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[1].c_str(),"PND") == 0) || (strcasecmp(splitmsg[1].c_str(),"CART") == 0))
				{
					return validatenumber(splitmsg[2]);
				}
				else if ((strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0)||
						(strcasecmp(splitmsg[1].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0) ||
						(strcasecmp(splitmsg[1].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[1].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[1].c_str(),"KELV") == 0))
				{
					return 504;
				}
			}
			else
			{
				return 501;
			}
		}
		else if ((strcasecmp(splitmsg[0].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRFT") == 0)||
					(strcasecmp(splitmsg[0].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[0].c_str(),"CUBM") == 0) ||
					(strcasecmp(splitmsg[0].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[0].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[0].c_str(),"KELV") == 0))
		{
			return 504;
		}
	
	return 0;
}

int tempsubcommands(vector<string> splitmsg)
{
	if ((strcasecmp(splitmsg[0].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[0].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[0].c_str(),"KELV") == 0))
	{
		if (splitmsg.size() == 3)
		{
			if ((strcasecmp(splitmsg[1].c_str(),"CELS") == 0) || (strcasecmp(splitmsg[1].c_str(),"FAHR") == 0) || (strcasecmp(splitmsg[1].c_str(),"KELV") == 0))
			{
				return validatenumber(splitmsg[2]);
				
			}
			else if ((strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0)||
					(strcasecmp(splitmsg[1].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0) ||
					(strcasecmp(splitmsg[1].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[1].c_str(),"PND") == 0) || (strcasecmp(splitmsg[1].c_str(),"CART") == 0))
			{
				return 504;
			}
		}
		else
		{
			return 501;
		}
	}
	else if ((strcasecmp(splitmsg[0].c_str(),"SQRMT") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRML") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRIN") == 0) || (strcasecmp(splitmsg[0].c_str(),"SQRFT") == 0)||
			(strcasecmp(splitmsg[0].c_str(),"LTR") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNU") == 0) || (strcasecmp(splitmsg[0].c_str(),"GALNI") == 0) || (strcasecmp(splitmsg[0].c_str(),"CUBM") == 0) ||
			(strcasecmp(splitmsg[0].c_str(),"KILO") == 0) || (strcasecmp(splitmsg[0].c_str(),"PND") == 0) || (strcasecmp(splitmsg[0].c_str(),"CART") == 0))
	{
		return 504;
	}
	
	return 0;
}

double calculatefromsqrmt (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0)
	{
		outp = inp * 0.00000038610;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0)
	{
		outp = inp * 1550.0031;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0)
	{
		outp = inp * 10.764;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromsqrml (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0)
	{
		outp = inp * 2589988.11;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0)
	{
		outp = inp * 4014489600;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0)
	{
		outp = inp * 27878400;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromsqrin (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0)
	{
		outp = inp * 0.00064516;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0)
	{
		outp = inp * 0.00000000024910;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0)
	{
		outp = inp * 0.0069444444;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromsqrft (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"SQRMT") == 0)
	{
		outp = inp * 0.09290304;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRML") == 0)
	{
		outp = inp * 0.000000035870;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRIN") == 0)
	{
		outp = inp * 144;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"SQRFT") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromltr (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0)
	{
		outp = inp * 0.26417205;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0)
	{
		outp = inp * 0.21996915;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0)
	{
		outp = inp * 0.001;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"LTR") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromgalnu (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"LTR") == 0)
	{
		outp = inp * 3.78541178;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0)
	{
		outp = inp * 0.83267382;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0)
	{
		outp = inp * 0.00378541;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromgalni (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"LTR") == 0)
	{
		outp = inp * 4.546092;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0)
	{
		outp = inp * 1.20095046;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0)
	{
		outp = inp * 0.00454609;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromcubm (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"LTR") == 0)
	{
		outp = inp * 1000;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"GALNU") == 0)
	{
		outp = inp * 264.172053;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"GALNI") == 0)
	{
		outp = inp * 219.969152;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CUBM") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromkilo (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"PND") == 0)
	{
		outp = inp * 2.20462262;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CART") == 0)
	{
		outp = inp * 5000;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"KILO") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefrompnd (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"KILO") == 0)
	{
		outp = inp * 0.45359237;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CART") == 0)
	{
		outp = inp * 2267.96185;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"PND") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromcart (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"KILO") == 0)
	{
		outp = inp * 0.0002;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"PND") == 0)
	{
		outp = inp * 0.00044092;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CART") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromcels (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"FAHR") == 0)
	{
		outp = (inp * 1.8000 ) + 32.00;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"KELV") == 0)
	{
		outp = inp + 273.15;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"CELS") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromfahr (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"CELS") == 0)
	{
		outp = (inp - 32)/1.8000;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"KELV") == 0)
	{
		outp = ((inp - 32)/1.8000) + 273.15;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"FAHR") == 0)
	{
		outp = inp;
	}
	return outp;
}

double calculatefromkelv (vector<string> splitmsg)
{
	double inp, outp = -1;
    std::istringstream strm(splitmsg[2]);
    strm >> inp;
	
	if (strcasecmp(splitmsg[1].c_str(),"CELS") == 0)
	{
		outp = inp - 273.15;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"FAHR") == 0)
	{
		outp = (1.8*(inp - 273.15)) + 32;
	}
	else if (strcasecmp(splitmsg[1].c_str(),"KELV") == 0)
	{
		outp = inp;
	}
	return outp;
}


void handle_client(THREADARGS *params) 
{
	char buffer[1024];
	struct sockaddr_in client;
	socklen_t clientLen;
	int ret;
	int sockfd;
	
	bool area_ready = params->temp.area_ready;
	bool vol_ready = params->temp.vol_ready;
	bool wgt_ready = params->temp.wgt_ready;
	bool temp_ready = params->temp.temp_ready;
	bool start = params->temp.start;
	int error_code = params->temp.error_code;
	
	clientLen = params->clientLen;
	client = params->client;
	sockfd = params->sockfd;
	
	memset(buffer, 0, sizeof(buffer));
	memcpy(buffer, params->buffer, sizeof(buffer));
		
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
	
		size_t pos = 0;
		string delim = " ";
		while ((pos=input_str.find(delim)) != std::string::npos)
		{
			splitmsg.push_back(input_str.substr(0, pos));
			input_str.erase(0,pos+delim.length());
		}

		splitmsg.push_back(input_str);
		error_code = 0;
		int temp_error = -1;
		
		if (splitmsg.size() >=1 && splitmsg.size() <=3)
		{
			if (strcasecmp(splitmsg[0].c_str(),"HELO") == 0)
			{
				if (splitmsg.size() == 2)
				{
					char hname[1024];
					gethostname(hname, sizeof(hname));
					if (strcasecmp(splitmsg[1].c_str(),hname) == 0)
					{
						start = true;;
						char* ipString = inet_ntoa(client.sin_addr);
						
						int sock_type;
						string type ="";
						socklen_t optlen = sizeof(sock_type);
						getsockopt(sockfd, SOL_SOCKET, SO_TYPE, &sock_type, &optlen);
						if (sock_type == SOCK_STREAM)
						{
							type = "(TCP)";
						}
						else if(sock_type == SOCK_DGRAM)
						{
							type = "(UDP)";
						}
						
						string str1 = "200 HELO ";
						string str2(ipString);
						string str3 = str1 + str2 + type;
						
						char message[str3.size()+1];
						stpcpy(message, str3.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 1" << endl;
						}
					
					}
					else
					{
						error_code = 500;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if (strcasecmp(splitmsg[0].c_str(),"HELP") == 0)
			{
				if (splitmsg.size() == 1)
				{
					if (start == true)
					{
						string str1 = "200 MENU: \n\t\t\tAREA: SQRMT, SQRML, SQRIN, SQRFT \n\t\t\tVOL : LTR, GALNU, GALNI, CUBM \n\t\t\tWGT : KILO, PND, CART \n\t\t\tTEMP: CELS, FAHR, KELV \n\t\tSubcommand format: <from_units> <to_units> <value>";
					
						char message[str1.size()+1];
						stpcpy(message, str1.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 2" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if (strcasecmp(splitmsg[0].c_str(),"AREA") == 0)
			{
				if (splitmsg.size() == 1)
				{
					if (start == true)
					{
						area_ready = true;
						vol_ready = false;
						wgt_ready = false;
						temp_ready = false;
						
						string str1 = "210 AREA Mode ready!";
					
						char message[str1.size()+1];
						stpcpy(message, str1.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 3" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if (strcasecmp(splitmsg[0].c_str(),"VOL") == 0)
			{
				if (splitmsg.size() == 1)
				{
					if (start == true)
					{
						area_ready = false;
						vol_ready = true;
						wgt_ready = false;
						temp_ready = false;
						
						string str1 = "220 VOL Mode ready!";
	
						char message[str1.size()+1];
						stpcpy(message, str1.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 4" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if (strcasecmp(splitmsg[0].c_str(),"WGT") == 0)
			{
				if (splitmsg.size() == 1)
				{
					if (start == true)
					{
						area_ready = false;
						vol_ready = false;
						wgt_ready = true;
						temp_ready = false;
						
						string str1 = "230 WGT Mode ready!";
					
						char message[str1.size()+1];
						stpcpy(message, str1.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 5" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if (strcasecmp(splitmsg[0].c_str(),"TEMP") == 0)
			{
				if (splitmsg.size() == 1)
				{
					if (start == true)
					{
						area_ready = false;
						vol_ready = false;
						wgt_ready = false;
						temp_ready = true;
						
						string str1 = "240 TEMP Mode ready!";
					
						char message[str1.size()+1];
						stpcpy(message, str1.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 6" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if (strcasecmp(splitmsg[0].c_str(),"BYE") == 0)
			{
				if (splitmsg.size() == 2)
				{
					char hname[1024];
					gethostname(hname, sizeof(hname));
					
					if (strcasecmp(splitmsg[1].c_str(),hname) == 0)
					{
						if (start == true)
						{
							area_ready = false;
							vol_ready = false;
							wgt_ready = false;
							temp_ready = false;
							
							char* ipString = inet_ntoa(client.sin_addr);
							int sock_type;
							string type ="";
							socklen_t optlen = sizeof(sock_type);
							getsockopt(sockfd, SOL_SOCKET, SO_TYPE, &sock_type, &optlen);
							if (sock_type == SOCK_STREAM)
							{
								type = "(TCP)";
							}
							else if(sock_type == SOCK_DGRAM)
							{
								type = "(UDP)";
							}
							string str1 = "200 BYE ";
							string str2(ipString);
							string str3 = str1 + str2 + type;
							
							char message[str3.size()+1];
							stpcpy(message, str3.c_str());
							
							ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
							if (ret < 0) 
							{
								cout << "Sendto error - 7" << endl;
							}
							
							{
								std::lock_guard<std::mutex> lock(map_lock);
								mclient.erase(str2);
							}
						}
						else
						{
							error_code = 503;
						}
					}
					else
					{
						error_code = 500;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if ((temp_error = areasubcommands(splitmsg)) == 1)
			{
				if (splitmsg.size() == 3)
				{
					if (area_ready == true)
					{
						string str1 = "250 ";
						
						double value = -1;
						if (strcasecmp(splitmsg[0].c_str(),"SQRMT") == 0)
						{
							value = calculatefromsqrmt(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"SQRML") == 0)
						{
							value = calculatefromsqrml(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"SQRIN") == 0)
						{
							value = calculatefromsqrin(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"SQRFT") == 0)
						{
							value = calculatefromsqrft(splitmsg);
						}
						
						string str2 = "";
						stringstream strm;
						strm << fixed << setprecision(10) << value;
						str2 += strm.str();
						
						//string str2 = std::to_string(value);
						string str3 = str1 + str2;
						char message[str3.size()+1];
						stpcpy(message, str3.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 8" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if ((temp_error = volsubcommands(splitmsg)) == 1)
			{
				if (splitmsg.size() == 3)
				{
					if (vol_ready == true)
					{
						string str1 = "250 ";
					
						double value = -1;
						if (strcasecmp(splitmsg[0].c_str(),"LTR") == 0)
						{
							value = calculatefromltr(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"GALNU") == 0)
						{
							value = calculatefromgalnu(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"GALNI") == 0)
						{
							value = calculatefromgalni(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"CUBM") == 0)
						{
							value = calculatefromcubm(splitmsg);
						}
						
						string str2 = "";
						stringstream strm;
						strm << fixed << setprecision(10) << value;
						str2 += strm.str();
	
						//string str2 = std::to_string(value);
						string str3 = str1 + str2;
						
						char message[str3.size()+1];
						stpcpy(message, str3.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 9" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if ((temp_error = wgtsubcommands(splitmsg)) == 1)
			{
				if (splitmsg.size() == 3)
				{
					if (wgt_ready == true)
					{
						string str1 = "250 ";
					
						double value = -1;
						if (strcasecmp(splitmsg[0].c_str(),"KILO") == 0)
						{
							value = calculatefromkilo(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"PND") == 0)
						{
							value = calculatefrompnd(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"CART") == 0)
						{
							value = calculatefromcart(splitmsg);
						}
						
						string str2 = "";
						stringstream strm;
						strm << fixed << setprecision(10) << value;
						str2 += strm.str();
						
						//string str2 = std::to_string(value);
						string str3 = str1 + str2;
						
						char message[str3.size()+1];
						stpcpy(message, str3.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 10" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else if ((temp_error = tempsubcommands(splitmsg)) == 1)
			{
				if (splitmsg.size() == 3)
				{
					if (temp_ready == true)
					{
						string str1 = "250 ";
					
						double value = -1;
						if (strcasecmp(splitmsg[0].c_str(),"CELS") == 0)
						{
							value = calculatefromcels(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"FAHR") == 0)
						{
							value = calculatefromfahr(splitmsg);
						}
						else if (strcasecmp(splitmsg[0].c_str(),"KELV") == 0)
						{
							value = calculatefromkelv(splitmsg);
						}
						
						string str2 = "";
						stringstream strm;
						strm << fixed << setprecision(10) << value;
						str2 += strm.str();
						
						//string str2 = std::to_string(value);
						string str3 = str1 + str2;
						
						char message[str3.size()+1];
						stpcpy(message, str3.c_str());
						
						ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
						if (ret < 0) 
						{
							cout << "Sendto error - 11" << endl;
						}
					}
					else
					{
						error_code = 503;
					}
				}
				else
				{
					error_code = 501;
				}
			}
			else
			{
				if (temp_error == 0 || temp_error == -1)
					error_code = 500;
				else
					error_code = temp_error;
				
			}
			
		}	
		else
		{
			error_code = 501;
		}
	}
	
	if (error_code != 0)
	{
		string str1;
		if ( error_code == 500)
			str1 = "500 Syntax Error, Command Unrecognized!";
		else if (error_code == 501)
			str1 = "501 Syntax Error in parameters or arguments!";
		else if (error_code == 503)
			str1 = "503 Bad sequence of commands!";
		else if (error_code = 504)
			str1 = "504 Bad conversion request!";
		else 
			str1 = "Invalid error!";
		
		char message[str1.size()+1];
		stpcpy(message, str1.c_str());
		
		ret = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&client, clientLen);
		if (ret < 0) 
		{
			cout << "Sendto error - 12" << endl;
		}
	}
	
	{
		std::lock_guard<std::mutex> lock(map_lock);
		char* clientIP = inet_ntoa(client.sin_addr);
		string cliIP(clientIP);
		map<string, CVAR>::iterator itr;
		for (itr = mclient.begin(); itr != mclient.end(); ++itr) 
		{
			if (itr->first == cliIP)
			{
				itr->second.area_ready = area_ready;
				itr->second.vol_ready = vol_ready;
				itr->second.wgt_ready = wgt_ready;
				itr->second.temp_ready = temp_ready;
				itr->second.start = start;
				itr->second.error_code = error_code;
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
		ReadServerConfigFile(argv);
		cout << "Extracted values from config file!" << endl;
		int sockfd, ret;
		struct sockaddr_in server, client;
		char buffer[1024];
		pid_t pid;
		socklen_t clientLen;
  
		sockfd = socket(AF_INET, SOCK_DGRAM, 0);
		if (sockfd < 0) 
		{
			cout << "Socket creating error!" << endl;
			return 1;
		}
		
		server.sin_family = AF_INET;
		server.sin_addr.s_addr = INADDR_ANY;
		
		if (udp_port != -1)
			server.sin_port = htons(udp_port);
		else
		{
			cout << "Incorrect port number: " << udp_port << endl;
			return 1;
		}

		if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) 
		{
			cout << "Socket binding error!" << endl;
			return 1;
		}
		
		cout << "Socket binded successfully!" << endl;
		while(true)
		{
			clientLen = sizeof(client);
			memset(buffer, 0, sizeof(buffer));
			
			ret = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&client, &clientLen);
			if (ret < 0) 
			{
				cout << "Recvfrom error - 1" << endl;
			} 
			else 
			{
				char* ipString = inet_ntoa(client.sin_addr);
				string ipstr(ipString);
				CVAR temp;
				
				{
					std::lock_guard<std::mutex> lock(map_lock);
					if (mclient.insert(pair<string,CVAR>(ipstr,temp)).second == true)
					{
						temp.area_ready = false;
						temp.vol_ready = false;
						temp.wgt_ready = false;
						temp.temp_ready = false;
						temp.start = false;
						temp.error_code = -1;
						mclient[ipstr] = temp;
					}
					else
					{
						map<string, CVAR>::iterator itr;
						for (itr = mclient.begin(); itr != mclient.end(); ++itr) 
						{
							if (itr->first == ipstr)	// check this condition
							{
								temp.area_ready = itr->second.area_ready;
								temp.vol_ready = itr->second.vol_ready;
								temp.wgt_ready = itr->second.wgt_ready;
								temp.temp_ready = itr->second.temp_ready;
								temp.start = itr->second.start;
								temp.error_code = itr->second.error_code;
							}
						}
					}
				}
				THREADARGS *params = new THREADARGS;
				params->sockfd = sockfd;
				memcpy(params->buffer, buffer, sizeof(buffer));
				params->client = client;
				params->clientLen = clientLen;
				params->temp = temp;
				
				std::thread client_thread(handle_client, params);
				client_thread.join();
				
			}
		}
		close(sockfd);
	}
    return 0;
}
