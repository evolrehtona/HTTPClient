#ifndef HTTPTCPCLIENT_H_INCLUDED
#define HTTPTCPCLIENT_H_INCLUDED

#include "tcpclient.h"

class HttpClient: public TcpClient
{
private:
public:
    string host;
    string port;
    void head(const string& url);
};


#endif // ECHOTCPCLIENT_H_INCLUDED

