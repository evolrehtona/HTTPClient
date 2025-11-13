#include "httpcli.h"
#include <iostream>

using std::cout, std::endl, std::cin;

HttpClientCLI::HttpClientCLI():CmdLineInterface("http> ")
{
    cout << "Very Simple HTTP Client v1.0" << endl << endl;
    initCmd();
}

void HttpClientCLI::initCmd()
{
    addCmd("help",CLI_CAST(HttpClientCLI::doHelp));
    // add code here
    addCmd("open",CLI_CAST(HttpClientCLI::doOpen));
    addCmd("close",CLI_CAST(HttpClientCLI::doClose));
    addCmd("head",CLI_CAST(HttpClientCLI::doHead));
    addCmd("cls",CLI_CAST(HttpClientCLI::doCls));
    addCmd("quit",CLI_CAST(HttpClientCLI::doQuit));
}

/*
   open hostname [port]

*/
void HttpClientCLI::doOpen(string cmd_argv[], int cmd_argc)
{
    if(cmd_argc==3)
    {
        // add code
        if (client.isConnected())
            cout << "Already connected" << endl;
        else
        {
            if (client.open(cmd_argv[1], cmd_argv[2]))
            {
                client.host = cmd_argv[1];
                client.port = cmd_argv[2];
                cout << "Connected successfully!";
            }
            else
                cout << "Error: Failed to connect!";
            cout << endl;
        }
    }
    else if(cmd_argc==2)
    {
        // add code
        if (client.isConnected())
            cout << "Already connected" << endl;
        else
        {
            if (client.open(cmd_argv[1], "http"))
            {
                client.host = cmd_argv[1];
                client.port = "80";
                cout << "Connected successfully!";
            }
            else
                cout << "Error: Failed to connect!";
            cout << endl;
        }
    }
    else
    {
        cout << "Error: Invalid command usage." << endl;
    }
}

void HttpClientCLI::doClose(string cmd_argv[], int cmd_argc)
{
    if (client.isConnected())
    {
        client.close();
        cout << "Connection closed" << endl;
    }
    else
    {
        cout << "No connection was established" << endl;
    }
    // add code
}

/*
     head [URL]
*/

void HttpClientCLI::doHead(string cmd_argv[], int cmd_argc)
{
    if (!client.isConnected())
    {
        cout << "No connection\n";
        return;
    }

    if(cmd_argc==2)
    {
        // add code here

        client.head(cmd_argv[1]);

    }
    else if(cmd_argc == 1)
    {
        // add code here
        string url;
        cout << "Input url: ";
        getline(cin, url);
        client.head(url);
    }
    else
    {
        cout << "Error: Invalid command usage." << endl;
    }
}

void HttpClientCLI::doHelp(string cmd_argv[], int cmd_argc)
{
    cout << "Please use the following commands:" << endl;
    cout << "- open  hostname [port]   Open connection to HTTP server" << endl;
    cout << "- head [url]              Send HTTP request with HEAD" << endl;
    cout << "- close                   Close connection" << endl;
    cout << "- help                    View command usage" << endl;
    cout << "- cls                     Clear the screen" << endl;
    cout << "- quit                    Quit program" << endl;
}

void HttpClientCLI::doCls(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc == 1)
        CmdLineInterface::clearScreen();
    else
        cout << "Error: Invalid command usage" << endl;
}

void HttpClientCLI::doQuit(string cmd_argv[], int cmd_argc)
{
    HttpClientCLI::doClose(cmd_argv, cmd_argc);
    CmdLineInterface::doQuit();
}
