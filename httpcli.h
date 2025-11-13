
#ifndef HTTPCLI_H_INCLUDED
#define HTTPCLI_H_INCLUDED

#include "cli.h"
#include "httpclient.h"

class HttpClientCLI : public CmdLineInterface {
private:
    HttpClient client;
public:
    HttpClientCLI();
    void initCmd();
private:
   //add code here
   void doOpen(string cmd_argv[], int cmd_argc);
   void doHead(string cmd_argv[], int cmd_argc);
   void doClose(string cmd_argv[], int cmd_argc);
   void doHelp(string cmd_argv[], int cmd_argc);
   void doCls(string cmd_argv[], int cmd_argc);
   void doQuit(string cmd_argv[], int cmd_argc);
};


#endif // ECHOCLI_H_INCLUDED
