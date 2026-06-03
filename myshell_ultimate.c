#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <signal.h>
#include <ctype.h>

#define MAX_INPUT 512
#define MAX_ARGS 64

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int isSafePath(const char *path) {
    for (size_t i = 0; i < strlen(path); i++) {
        char c = path[i];
        if (!(isalnum(c) || c == '/' || c == '.' || c == '_' || c == '-')) {
            return 0;
        }
    }
    return 1;
}

void executeSafe(char *const args[]) {
    pid_t pid = fork();

    if (pid == 0) {
        signal(SIGINT, SIG_DFL);
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else if (pid > 0) {
        wait(NULL);
    } else {
        perror("fork");
    }
}

void setColor(char code[]) {
    if (strcmp(code, "a") == 0) printf("\033[92m");
    else if (strcmp(code, "c") == 0) printf("\033[91m");
    else if (strcmp(code, "e") == 0) printf("\033[93m");
    else if (strcmp(code, "f") == 0) printf("\033[97m");
    else printf("Unknown color\n");
}

void calculator() {
    char op;
    int n, i;
    double num, ans;

    printf("Operator (+ - * /): ");
    scanf(" %c", &op);

    printf("How many numbers: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid count\n");
        clearInputBuffer();
        return;
    }

    printf("Enter number 1: ");
    scanf("%lf", &ans);

    for (i = 2; i <= n; i++) {
        printf("Enter number %d: ", i);
        scanf("%lf", &num);

        if (op == '+') ans += num;
        else if (op == '-') ans -= num;
        else if (op == '*') ans *= num;
        else if (op == '/') {
            if (num == 0) {
                printf("Division by zero blocked\n");
                clearInputBuffer();
                return;
            }
            ans /= num;
        }
    }

    printf("Answer = %.2lf\n", ans);
    clearInputBuffer();
}

void deviceInfo() {
    printf("\033[96m\n=== DEVICE INFO ===\n");

    char *unameArgs[] = {"uname", "-r", NULL};
    executeSafe(unameArgs);

    printf("\nCPU Info:\n");
    char *cpuArgs[] = {"sh", "-c", "cat /proc/cpuinfo | head -15", NULL};
    executeSafe(cpuArgs);

    printf("\nRAM Info:\n");
    char *ramArgs[] = {"sh", "-c", "cat /proc/meminfo | head -5", NULL};
    executeSafe(ramArgs);

    printf("\nStorage Info:\n");
    char *dfArgs[] = {"df", "-h", "/", NULL};
    executeSafe(dfArgs);

    printf("\033[0m");
}

void duckDuckGo() {
    char choice[10];
    char query[150];

    printf("\n1. Open Homepage\n2. Search\nChoose: ");
    fgets(choice, sizeof(choice), stdin);

    if (choice[0] == '1') {
        char *args[] = {
            "am", "start", "-a",
            "android.intent.action.VIEW",
            "-d", "https://duckduckgo.com",
            NULL
        };
        executeSafe(args);
    } else if (choice[0] == '2') {
        printf("Search query: ");
        fgets(query, sizeof(query), stdin);
        query[strcspn(query, "\n")] = 0;

        for (int i = 0; query[i]; i++) {
            if (query[i] == ' ')
                query[i] = '+';
        }

        char url[256];
        snprintf(url, sizeof(url),
                 "https://duckduckgo.com/?q=%s", query);

        char *args[] = {
            "am", "start", "-a",
            "android.intent.action.VIEW",
            "-d", url,
            NULL
        };

        executeSafe(args);
    }
}

void systemControl(char target[], char action[]) {
    if (strcmp(target, "wifi") == 0) {
        printf("Opening WiFi settings...\n");

        char *args[] = {
            "am", "start",
            "-n",
            "com.android.settings/.wifi.WifiSettings",
            NULL
        };

        executeSafe(args);
    }

    else if (strcmp(target, "bluetooth") == 0) {
        printf("Opening Bluetooth settings...\n");

        char *args[] = {
            "am", "start",
            "-a",
            "android.settings.BLUETOOTH_SETTINGS",
            NULL
        };

        executeSafe(args);
    }
}

void flashKit() {
    char mode[10];
    char company[10];
    char rom_path[150];

    printf("\n=====================================\n");
    printf("      S OS SAFE FLASH KIT v2.0\n");
    printf("=====================================\n");
    printf("1. Unlock Bootloader\n");
    printf("2. Flash Recovery / ROM\n");
    printf("Choose: ");

    fgets(mode, sizeof(mode), stdin);

    if (mode[0] == '1') {

        printf("\nChecking fastboot devices...\n");
        char *devArgs[] = {"fastboot", "devices", NULL};
        executeSafe(devArgs);

        printf("\n1. Pixel/Moto/OnePlus\n");
        printf("2. Xiaomi/Redmi/POCO\n");
        printf("3. Samsung\n");
        printf("Choose brand: ");

        fgets(company, sizeof(company), stdin);

        printf("\nWARNING: Unlocking wipes data.\n");
        printf("Continue? (yes/no): ");

        char confirm[10];
        fgets(confirm, sizeof(confirm), stdin);

        if (strncmp(confirm, "yes", 3) != 0) {
            printf("Cancelled.\n");
            return;
        }

        if (company[0] == '1') {
            char *unlockArgs[] = {
                "fastboot",
                "flashing",
                "unlock",
                NULL
            };
            executeSafe(unlockArgs);
        }

        else if (company[0] == '2') {
            printf("Xiaomi path selected.\n");
            printf("Manual authorization may still be required.\n");
        }

        else if (company[0] == '3') {
            printf("Samsung requires Download Mode.\n");
        }
    }

    else if (mode[0] == '2') {

        printf("\n1. Flash Recovery\n");
        printf("2. Run flash-all script\n");
        printf("Choose: ");

        char choice[10];
        fgets(choice, sizeof(choice), stdin);

        if (choice[0] == '1') {

            printf("Enter image path: ");
            fgets(rom_path, sizeof(rom_path), stdin);
            rom_path[strcspn(rom_path, "\n")] = 0;

            if (!isSafePath(rom_path)) {
                printf("Unsafe path blocked.\n");
                return;
            }

            printf("Confirm flash? (yes/no): ");
            char confirm[10];
            fgets(confirm, sizeof(confirm), stdin);

            if (strncmp(confirm, "yes", 3) != 0) {
                printf("Cancelled.\n");
                return;
            }

            char *flashArgs[] = {
                "fastboot",
                "flash",
                "recovery",
                rom_path,
                NULL
            };

            executeSafe(flashArgs);

            char *rebootArgs[] = {
                "fastboot",
                "reboot-recovery",
                NULL
            };

            executeSafe(rebootArgs);
        }

        else if (choice[0] == '2') {

            if (access("flash-all.sh", F_OK) == 0) {
                char *args[] = {"sh", "flash-all.sh", NULL};
                executeSafe(args);
            } else {
                printf("flash-all.sh not found.\n");
            }
        }
    }
}

void runCommand(char input[]) {
    char *args[MAX_ARGS];
    int i = 0;

    args[i] = strtok(input, " ");

    while (args[i] != NULL && i < MAX_ARGS - 1) {
        i++;
        args[i] = strtok(NULL, " ");
    }

    if (args[0] == NULL)
        return;

    executeSafe(args);
}

int main() {
    char input[MAX_INPUT];
    char arg[100];
    char cwd[1024];

    signal(SIGINT, SIG_IGN);

    printf("\033[92m");
    printf("Welcome to S OS Terminal v2.0\n");
    printf("Type 'exit' to quit.\n");
    printf("\033[0m");

    while (1) {

        if (getcwd(cwd, sizeof(cwd)) != NULL)
            printf("\033[94m%s\033[0m > ", cwd);
        else
            printf("> ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0)
            continue;

        if (strcmp(input, "exit") == 0) {
            printf("\033[0m");
            break;
        }

        else if (strncmp(input, "cd ", 3) == 0) {

            if (chdir(input + 3) != 0)
                perror("cd failed");
        }

        else if (strcmp(input, "cd") == 0) {

            char *home = getenv("HOME");

            if (home != NULL)
                chdir(home);
        }

        else if (strcmp(input, "time") == 0) {

            time_t t;
            time(&t);
            printf("%s", ctime(&t));
        }

        else if (strcmp(input, "clear") == 0) {

            char *args[] = {"clear", NULL};
            executeSafe(args);
        }

        else if (strcmp(input, "calc") == 0)
            calculator();

        else if (strcmp(input, "deviceinfo") == 0)
            deviceInfo();

        else if (strcmp(input, "duckduckgo") == 0)
            duckDuckGo();

        else if (strcmp(input, "flashkit") == 0)
            flashKit();

        else if (strncmp(input, "wifi ", 5) == 0)
            systemControl("wifi", input + 5);

        else if (strncmp(input, "bluetooth ", 10) == 0)
            systemControl("bluetooth", input + 10);

        else if (strncmp(input, "bt ", 3) == 0)
            systemControl("bluetooth", input + 3);

        else if (strncmp(input, "color ", 6) == 0) {
            sscanf(input + 6, "%99s", arg);
            setColor(arg);
        }


        else if (strcmp(input, "help") == 0) {

            printf("\033[96m");

            printf("\n=====================================\n");
            printf("         S OS TERMINAL HELP\n");
            printf("=====================================\n");

            printf("\nBASIC COMMANDS:\n");
            printf("  help                 Show help menu\n");
            printf("  clear                Clear terminal\n");
            printf("  exit                 Exit shell\n");
            printf("  time                 Show current time\n");
            printf("  cd <folder>          Change directory\n");

            printf("\nTOOLS:\n");
            printf("  calc                 Calculator\n");
            printf("  deviceinfo           Device info\n");
            printf("  duckduckgo           Search browser\n");

            printf("\nANDROID TOOLS:\n");
            printf("  unlock bootloader    Unlock bootloader\n");
            printf("  flash rom            Flash ROM package\n");
            printf("  flashkit             Advanced flash toolkit\n");

            printf("\nWARNINGS:\n");
            printf("  Flashing may:\n");
            printf("   - Erase data\n");
            printf("   - Brick device\n");
            printf("   - Void warranty\n");
            printf("   - Cause bootloops\n");

            printf("\nUSER RESPONSIBILITY:\n");
            printf("  User is fully responsible for all actions.\n");
            printf("  S OS is not responsible for damage.\n");

            printf("\n=====================================\n");

            printf("\033[0m");
        }

        else if (strcmp(input, "unlock bootloader") == 0) {

            printf("\033[91m");

            printf("\n=====================================\n");
            printf("        BOOTLOADER UNLOCK\n");
            printf("=====================================\n");

            printf("\nDANGER WARNING:\n");
            printf("Unlocking bootloader will erase all data.\n");
            printf("Wrong operations may brick device.\n");
            printf("Warranty may become void.\n");

            printf("\nUser takes full responsibility.\n");

            printf("\nContinue? (yes/no): ");

            char confirm[20];
            fgets(confirm, sizeof(confirm), stdin);

            if (strncmp(confirm, "yes", 3) != 0) {
                printf("Cancelled.\n");
                printf("\033[0m");
                continue;
            }

            char *checkArgs[] = {
                "fastboot",
                "devices",
                NULL
            };

            executeSafe(checkArgs);

            char *unlockArgs[] = {
                "fastboot",
                "flashing",
                "unlock",
                NULL
            };

            executeSafe(unlockArgs);

            printf("\nCheck device screen for confirmation.\n");

            printf("\033[0m");
        }

        else if (strcmp(input, "flash rom") == 0) {

            char rom[200];

            printf("\033[91m");

            printf("\n=====================================\n");
            printf("            FLASH ROM\n");
            printf("=====================================\n");

            printf("\nEXTREME WARNING:\n");
            printf("Wrong ROM may permanently brick device.\n");
            printf("Flashing wipes data on some devices.\n");
            printf("Do NOT disconnect cable while flashing.\n");
            printf("Battery should be above 50%%.\n");

            printf("\nUser is fully responsible for damage.\n");

            printf("\nEnter ROM ZIP/IMG path: ");

            fgets(rom, sizeof(rom), stdin);
            rom[strcspn(rom, "\n")] = 0;

            if (!isSafePath(rom)) {
                printf("Unsafe path blocked.\n");
                printf("\033[0m");
                continue;
            }

            printf("\nContinue flashing? (yes/no): ");

            char confirm[20];
            fgets(confirm, sizeof(confirm), stdin);

            if (strncmp(confirm, "yes", 3) != 0) {
                printf("Cancelled.\n");
                printf("\033[0m");
                continue;
            }

            char *checkArgs[] = {
                "fastboot",
                "devices",
                NULL
            };

            executeSafe(checkArgs);

            char *flashArgs[] = {
                "fastboot",
                "update",
                rom,
                NULL
            };

            executeSafe(flashArgs);

            char *rebootArgs[] = {
                "fastboot",
                "reboot",
                NULL
            };

            executeSafe(rebootArgs);

            printf("\nROM flashing command completed.\n");

            printf("\033[0m");
        }

        else
            runCommand(input);
    }

    return 0;
}
