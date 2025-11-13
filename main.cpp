#include "httpcli.h"
#include <iostream>

using std::cin, std::cout;

int main()
{
    system("start cmd");

    system("pause");

    char choice;
    cout << "Continue (y/n): ";
    cin >> choice;

    if (tolower(choice) != 'y')
        return 0;


    HttpClientCLI cli;
    cli.run();
    return 0;
}
