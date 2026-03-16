/*
 * ╔══════════════════════════════════════════════╗
 * ║   NEXUS Banking System — Entry Point         ║
 * ╚══════════════════════════════════════════════╝
 */

#include "Bank.h"
#include "Utils.h"
#include <iostream>

int main() {
    Utils::setConsoleUTF8();
    NexusBank bank;
    bank.seedDemoData();
    bank.run();
    return 0;
}
