#include "httpclient.h"
#include <iostream>
#include <string.h>

using std::cout, std::endl;

void HttpClient::head(const string& url)
{
    string request = "HEAD " + url + " HTTP/1.1\r\n";

    request += "Host: ";
    request += host;
    if (port != "80")
        request += (":" + port);
    else
        request += ":80";
    request += "\r\n";

    request += "Connection: keep-alive\r\n";
    request += "\r\n";

    cout << "Sending request:\n" << request << endl;
    if (sendStringRequest(request) < 0)
    {
        cout << "Error: Failed to send request." << endl;
        return;
    }

    char buffer[2048];
    int bytesReceived;

    cout << "\t\t\t\t\t\a--- Server Response ---" << endl;
    while (true)
    {
        bytesReceived = recvGetLine(buffer, sizeof(buffer));

        if (bytesReceived < 0)
        {
            cout << "Error or connection closed by server." << endl;
            this->connected = false;
            this->localsocket.close();
            break;
        }

        if (bytesReceived == 0)
        {
            cout << "Server closed connection." << endl;
            this->connected = false;
            this->localsocket.close();
            break;
        }

        if (strlen(buffer) == 0)
        {
            break;
        }

        cout << buffer << endl;
    }

    for (int i = 0; i < 160; ++i)
        cout << "~";
    cout << endl;
}
