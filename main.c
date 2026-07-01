#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <stdlib.h>
// for colours in output
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define GREEN   "\033[32m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
//use of structure
struct BattingStats {
    int matches;
    int runs;
    int fifties;
    int hundreds;
    float strikeRate;
    float average;};
struct BowlingStats {
    int matches;
    int wickets;
    float economy;};
struct Player {
    char name[60];
    char country[40];    
    char category[20];   
    int jersey;
    struct BattingStats bat[3]; 
    struct BowlingStats bowl[3];}; 
//for styles in output
void printHeader(const char* text) {
    printf("\n%s============================================================%s\n", BLUE, RESET);
    printf("%s|%s %-58s %s|%s\n", BLUE, BOLD, text, BLUE, RESET);
    printf("%s============================================================%s\n", BLUE, RESET);}
void printSection(const char* text) {
    printf("\n%s==================== %s ====================%s\n", YELLOW, text, RESET);}
void printDivider() {
    printf("%s*************************************************************%s\n",CYAN, RESET);}
//calculation of average and showing stats
float calculateAverage(int runs, int matches) {
    return matches == 0 ? 0.0 :runs / matches;}
void printBattingStats(struct BattingStats b, char format[]) {
    printf("\n%s%s FORMAT BATTING STATISTICS%s\n", GREEN, format, RESET);
    printDivider();
    printf("   Matches Played: %s%d%s\n", BOLD, b.matches, RESET);
    printf("   Total Runs: %s%d%s\n", BOLD, b.runs, RESET);
    printf("   Batting Average: %s%.2f%s\n", BOLD, b.average, RESET);
    printf("   Strike Rate: %s%.2f%s\n", BOLD, b.strikeRate, RESET);
    printf("   Half Centuries: %s%d%s\n", BOLD, b.fifties, RESET);
    printf("   Centuries: %s%d%s\n", BOLD, b.hundreds, RESET);}
void printBowlingStats(struct BowlingStats bw, char format[]) {
    printf("\n%s%s FORMAT BOWLING STATISTICS%s\n", GREEN, format, RESET);
    printDivider();
    printf("   Matches Played: %s%d%s\n", BOLD, bw.matches, RESET);
    printf("   Total Wickets: %s%d%s\n", BOLD, bw.wickets, RESET);
    printf("   Economy Rate: %s%.2f%s\n", BOLD, bw.economy, RESET);}
void showPlayer(struct Player p) {
    printHeader("PLAYER PROFILE");
    printf("\n%sPERSONAL INFORMATION%s\n",RED, RESET);
    printDivider();
    printf("   Name: %s%s%s\n", BOLD, p.name, RESET);
    printf("   Country: %s%s%s\n", BOLD, p.country, RESET);
    printf("   Role: %s%s%s\n", BOLD, p.category, RESET);
    printf("   Jersey Number: %s%d%s\n", BOLD, p.jersey, RESET);
    printDivider();
    if(strcmp(p.category, "Batsman") == 0 || strcmp(p.category, "Allrounder") == 0) {
        printSection("BATTING RECORDS");
        if(p.bat[0].matches > 0) printBattingStats(p.bat[0], "ODI");
        if(p.bat[1].matches > 0) printBattingStats(p.bat[1], "T20");
        if(p.bat[2].matches > 0) printBattingStats(p.bat[2], "TEST");}
    if(strcmp(p.category, "Bowler") == 0 || strcmp(p.category, "Allrounder") == 0) {
        printSection("BOWLING RECORDS");
        if(p.bowl[0].matches > 0) printBowlingStats(p.bowl[0], "ODI");
        if(p.bowl[1].matches > 0) printBowlingStats(p.bowl[1], "T20");
        if(p.bowl[2].matches > 0) printBowlingStats(p.bowl[2], "TEST");}}
// search option for user
int searchByName(struct Player arr[], int size, char name[]) {
    for(int i = 0; i < size; i++) {
        if(strcasecmp(arr[i].name, name) == 0) {
            return i;}}
    return -1;}
//ranking setting for ODI batting
int compareBattingODI(const void *a, const void *b) {
    struct Player *p1 = (struct Player *)a;
    struct Player *p2 = (struct Player *)b;
    if((*p2).bat[0].average > (*p1).bat[0].average) return 1;
    if((*p2).bat[0].average < (*p1).bat[0].average) return -1;
    return 0;}
//for T20 batting
int compareBattingT20(const void *a, const void *b) {
    struct Player *p1 = (struct Player *)a;
    struct Player *p2 = (struct Player *)b;
    if((*p2).bat[1].average > (*p1).bat[1].average) return 1;
    if((*p2).bat[1].average < (*p1).bat[1].average) return -1;
    return 0;}
//for test batting
int compareBattingTEST(const void *a, const void *b) {
    struct Player *p1 = (struct Player *)a;
    struct Player *p2 = (struct Player *)b;
    if((*p2).bat[2].average > (*p1).bat[2].average) return 1;
    if((*p2).bat[2].average < (*p1).bat[2].average) return -1;
    return 0;}
//for ODI bowling
int compareBowlingODI(const void *a, const void *b) {
    struct Player *p1 = (struct Player *)a;
    struct Player *p2 = (struct Player *)b;
    if((*p2).bowl[0].wickets > (*p1).bowl[0].wickets) return 1;
    if((*p2).bowl[0].wickets < (*p1).bowl[0].wickets) return -1;
    return 0;}
//for T20 bowling
int compareBowlingT20(const void *a, const void *b) {
    struct Player *p1 = (struct Player *)a;
    struct Player *p2 = (struct Player *)b;
    if((*p2).bowl[1].wickets > (*p1).bowl[1].wickets) return 1;
    if((*p2).bowl[1].wickets < (*p1).bowl[1].wickets) return -1;
    return 0;}
//for test bowling
int compareBowlingTEST(const void *a, const void *b) {
    struct Player *p1 = (struct Player *)a;
    struct Player *p2 = (struct Player *)b;
    if((*p2).bowl[2].wickets > (*p1).bowl[2].wickets) return 1;
    if((*p2).bowl[2].wickets < (*p1).bowl[2].wickets) return -1;
    return 0;}
//for alrounders
int compareAllRounder(const void *a, const void *b) {
    struct Player *p1 = (struct Player *)a;
    struct Player *p2 = (struct Player *)b;
    float rating1 = 0, rating2 = 0;
//batting contribution
    for(int i = 0; i < 3; i++) {
        if((*p1).bat[i].matches > 0) {
            rating1 += (*p1).bat[i].average * 2;}
        if((*p2).bat[i].matches > 0) {
            rating2 += (*p2).bat[i].average * 2;}}
//bowling contribution
    for(int i = 0; i < 3; i++) {
        if((*p1).bowl[i].matches > 0) {
            rating1 += (*p1).bowl[i].wickets;}
        if((*p2).bowl[i].matches > 0) {
            rating2 += (*p2).bowl[i].wickets;}}
    if(rating2 > rating1) return 1;
    if(rating2 < rating1) return -1;
    return 0;}
// ranking option
void showSpecificRanking(struct Player players[], int count, int choice) {
    struct Player filteredPlayers[25];
    int filteredCount = 0;
    for(int i = 0; i < count; i++) {
        int includePlayer = 0;
        switch(choice) {
            case 1: if((strcmp(players[i].category, "Batsman") == 0 || 
                       strcmp(players[i].category, "Allrounder") == 0) &&
                      players[i].bat[0].matches > 10) includePlayer = 1; break;
            case 2: if((strcmp(players[i].category, "Batsman") == 0 || 
                       strcmp(players[i].category, "Allrounder") == 0) &&
                      players[i].bat[1].matches > 5) includePlayer = 1; break;
            case 3: if((strcmp(players[i].category, "Batsman") == 0 || 
                       strcmp(players[i].category, "Allrounder") == 0) &&
                      players[i].bat[2].matches > 5) includePlayer = 1; break;
            case 4: if((strcmp(players[i].category, "Bowler") == 0 || 
                       strcmp(players[i].category, "Allrounder") == 0) &&
                      players[i].bowl[0].matches > 10) includePlayer = 1; break;
            case 5: if((strcmp(players[i].category, "Bowler") == 0 || 
                       strcmp(players[i].category, "Allrounder") == 0) &&
                      players[i].bowl[1].matches > 5) includePlayer = 1; break;
            case 6: if((strcmp(players[i].category, "Bowler") == 0 || 
                       strcmp(players[i].category, "Allrounder") == 0) &&
                      players[i].bowl[2].matches > 5) includePlayer = 1; break;
            case 7: if(strcmp(players[i].category, "Allrounder") == 0 &&
                      players[i].bat[0].matches > 10 && players[i].bowl[0].matches > 10) 
                      includePlayer = 1; break;}
        if(includePlayer) filteredPlayers[filteredCount++] = players[i];}
    if(filteredCount == 0) {
        printf("\n%sNo qualified players found for this ranking!%s\n", RED, RESET);
        printf("%sPlayers need minimum matches to qualify.%s\n\n", CYAN, RESET);
        return;}
    const char* headers[] = {
        "TOP 5 ODI BATSMAN", "TOP 5 T20 BATSMAN", "TOP 5 TEST BATSMAN", "TOP 5 ODI BOWLERS", "TOP 5 T20 BOWLERS", "TOP 5 TEST BOWLERS", "TOP 5 ALL-ROUNDERS"};
    int (*compareFuncs[])(const void*, const void*) = {
        compareBattingODI, compareBattingT20, compareBattingTEST,
        compareBowlingODI, compareBowlingT20, compareBowlingTEST,
        compareAllRounder};
    qsort(filteredPlayers, filteredCount, sizeof(struct Player), compareFuncs[choice-1]);
    printHeader(headers[choice-1]);
    printf("\n");
    if(choice >= 1 && choice <= 3) {
 // For batsman rankings
        printf("%-4s %-25s %-15s %-15s %-15s\n", 
               "Rank", "Player", "Country", "Batting Avg", "Matches");}
    else if(choice >= 4 && choice <= 6) {
 // For bowlers rankings
        printf("%-4s %-25s %-15s %-15s %-15s\n", 
               "Rank", "Player", "Country", "Total Wickets", "Matches");}
// For all-rounders rankings
    else {
        printf("%-4s %-25s %-15s %-12s %-12s %-12s\n", 
               "Rank", "Player", "Country", "Total Runs", "Total Wkts", "Rating");}
    printDivider();
    int displayCount = (filteredCount < 5) ? filteredCount : 5;
    for(int i = 0; i < displayCount; i++) {
        char rankSymbol[10];
        if(i == 0) strcpy(rankSymbol, "1st");
        else if(i == 1) strcpy(rankSymbol, "2nd");
        else if(i == 2) strcpy(rankSymbol, "3rd");
        else sprintf(rankSymbol, "%dth", i+1);
        if(choice >= 1 && choice <= 3) {
            float avg;
            int matches;
            if(choice == 1) { avg = filteredPlayers[i].bat[0].average; matches = filteredPlayers[i].bat[0].matches; }
            else if(choice == 2) { avg = filteredPlayers[i].bat[1].average; matches = filteredPlayers[i].bat[1].matches; }
            else { avg = filteredPlayers[i].bat[2].average; matches = filteredPlayers[i].bat[2].matches; }
            printf("%-4s %-25s %-15s %-15.2f %-15d\n", 
                   rankSymbol, filteredPlayers[i].name, filteredPlayers[i].country,
                   avg, matches);}
        else if(choice >= 4 && choice <= 6) {
            int wickets, matches;
            if(choice == 4) { wickets = filteredPlayers[i].bowl[0].wickets; matches = filteredPlayers[i].bowl[0].matches; }
            else if(choice == 5) { wickets = filteredPlayers[i].bowl[1].wickets; matches = filteredPlayers[i].bowl[1].matches; }
            else { wickets = filteredPlayers[i].bowl[2].wickets; matches = filteredPlayers[i].bowl[2].matches; }
            printf("%-4s %-25s %-15s %-15d %-15d\n", 
                   rankSymbol, filteredPlayers[i].name, filteredPlayers[i].country,
                   wickets, matches);}
        else {
            float rating = 0;
            int totalRuns = 0, totalWickets = 0;
            for(int j = 0; j < 3; j++) {
                if(filteredPlayers[i].bat[j].matches > 0) {
                    rating += filteredPlayers[i].bat[j].average * 2;
                    totalRuns += filteredPlayers[i].bat[j].runs;}
                if(filteredPlayers[i].bowl[j].matches > 0) {
                    rating += filteredPlayers[i].bowl[j].wickets;
                    totalWickets += filteredPlayers[i].bowl[j].wickets;}}
            printf("%-4s %-25s %-15s %-12d %-12d %-12.1f\n", 
                   rankSymbol, filteredPlayers[i].name, filteredPlayers[i].country,
                   totalRuns, totalWickets, rating);}}}
void showICCRankings(struct Player players[], int count) {
    printf("\n%sICC RANKINGS DASHBOARD%s\n", MAGENTA, RESET);
    printDivider();
    printf("%s1.%s Top 5 ODI Batsman\n", GREEN, RESET);
    printf("%s2.%s Top 5 T20 Batsman\n", GREEN, RESET);
    printf("%s3.%s Top 5 Test Batsman\n", GREEN, RESET);
    printf("%s4.%s Top 5 ODI Bowlers\n", GREEN, RESET);
    printf("%s5.%s Top 5 T20 Bowlers\n", GREEN, RESET);
    printf("%s6.%s Top 5 Test Bowlers\n", GREEN, RESET);
    printf("%s7.%s Top 5 All-rounders\n", GREEN, RESET);
    printf("%s8.%s Back to Main Menu\n", GREEN, RESET);
    printDivider();
    printf("%sEnter your choice (1-8): %s", YELLOW, RESET);
    int choice;
    if(scanf("%d", &choice) != 1) {
        printf("%sInvalid input! Please enter a number.%s\n", RED, RESET);
        while(getchar() != '\n');
        return;}
    if(choice == 8) return;
    if(choice < 1 || choice > 7) {
        printf("%sInvalid choice! Please select 1-7.%s\n", RED, RESET);
        return;}
    showSpecificRanking(players, count, choice);}
//player comparison
void comparePlayers(struct Player p1, struct Player p2) {
    printHeader("PLAYER COMPARISON");
    printf("\n%sHEAD-TO-HEAD COMPARISON%s\n",CYAN, RESET);
    printf("%-30s %-25s %-25s\n", "", p1.name, p2.name);
    printDivider();
    printf("%-30s %-25s %-25s\n", "Country", p1.country, p2.country);
    printf("%-30s %-25s %-25s\n", "Role", p1.category, p2.category);
    printf("%-30s %-25d %-25d\n", "Jersey No.", p1.jersey, p2.jersey);
    printDivider();
    if((strcmp(p1.category, "Batsman") == 0 || strcmp(p1.category, "Allrounder") == 0) &&
       (strcmp(p2.category, "Batsman") == 0 || strcmp(p2.category, "Allrounder") == 0)) {
        printSection("BATTING COMPARISON");
        char *formats[3] = {"ODI", "T20", "TEST"};
        for(int i = 0; i < 3; i++) {
            if(p1.bat[i].matches > 0 || p2.bat[i].matches > 0) {
                printf("\n%s%s FORMAT%s\n", BOLD, formats[i], RESET);
                printf("  Total Runs:      %-12d  vs  %-12d\n",p1.bat[i].runs, p2.bat[i].runs); 
                float avg1 = calculateAverage(p1.bat[i].runs, p1.bat[i].matches);
                float avg2 = calculateAverage(p2.bat[i].runs, p2.bat[i].matches);
                printf("  Batting Average: %-12.2f  vs  %-12.2f\n",avg1,avg2);
                printf("  Strike Rate:     %-12.2f  vs  %-12.2f\n",p1.bat[i].strikeRate, p2.bat[i].strikeRate);
                printf("  Half Centuries:  %-12d  vs  %-12d\n",p1.bat[i].fifties, p2.bat[i].fifties);
                printf("  Centuries:       %-12d  vs  %-12d\n",p1.bat[i].hundreds, p2.bat[i].hundreds);}}}
    if((strcmp(p1.category, "Bowler") == 0 || strcmp(p1.category, "Allrounder") == 0) &&
       (strcmp(p2.category, "Bowler") == 0 || strcmp(p2.category, "Allrounder") == 0)) {
        printSection("BOWLING COMPARISON");
        char *formats[3] = {"ODI", "T20", "TEST"};
        for(int i = 0; i < 3; i++) {
            if(p1.bowl[i].matches > 0 || p2.bowl[i].matches > 0) {
                printf("\n%s%s FORMAT%s\n", BOLD, formats[i], RESET);
                printf("  Total Wickets:   %-12d  vs  %-12d\n",p1.bowl[i].wickets, p2.bowl[i].wickets);
                printf("  Economy Rate:    %-12.2f  vs  %-12.2f\n",p1.bowl[i].economy, p2.bowl[i].economy);
                printf("  Matches Played:  %-12d  vs  %-12d\n",p1.bowl[i].matches, p2.bowl[i].matches);}}}}
//Menu option
void printWelcomeMessage() {
    printf("\n%s=============================================================%s\n",RED, RESET);
    printf("%s|%s                    WELCOME TO                          %s|%s\n", BLUE, BOLD, BLUE, RESET);
    printf("%s|%s           NIAZI CRICKET ANALYTICS CENTER               %s|%s\n", BLUE, YELLOW, BLUE, RESET);
    printf("%s=============================================================%s\n\n",RED, RESET);}
void printMenu() {
    printf("%sMAIN DASHBOARD%s\n",BLUE,RESET);
    printDivider();
    printf("%s1.%s Search Player by Name\n", GREEN, RESET);
    printf("%s2.%s Compare Two Players\n", GREEN, RESET);
    printf("%s3.%s ICC Rankings\n", GREEN, RESET);
    printf("%s4.%s Exit Program\n", GREEN, RESET);
    printDivider();
    printf("%sSelect an option (1-4): %s",YELLOW, RESET);}
void printGoodbye() {
    printf("\n%s============================================================%s\n", BLUE, RESET);
    printf("%s|%s                     THANK YOU FOR USING                        %s|%s\n", BLUE, BOLD, BLUE, RESET);
    printf("%s|%s                    NIAZI CRICKET ANALYZER                                  %s|%s\n", BLUE, WHITE, BLUE, RESET);
    printf("%s============================================================%s\n\n", BLUE, RESET);}
//PLAYER INITIALIZATION 
void initializePlayers(struct Player players[], int *count) {
    struct Player tempPlayers[] = {
        // Top Batsmen
        {"Virat Kohli", "India", "Batsman", 18, 
            {{292, 13848, 72, 50, 93.0, 58.0}, {117, 4037, 37, 1, 138.0, 52.0}, {113, 8848, 29, 29, 55.0, 49.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        {"Babar Azam", "Pakistan", "Batsman", 56,
            {{117, 5729, 26, 19, 89.0, 57.0}, {108, 3698, 33, 3, 130.0, 41.0}, {49, 3898, 9, 9, 52.0, 48.0}}, {{0,0,0}, {0,0,0}, {0,0,0}}},
        {"Rohit Sharma", "India", "Batsman", 45,
            {{262, 10709, 54, 31, 90.0, 49.0}, {151, 3974, 29, 5, 139.0, 31.0}, {59, 4137, 15, 12, 55.0, 45.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        {"Steve Smith", "Australia", "Batsman", 49,
            {{155, 5446, 27, 12, 86.0, 43.0}, {63, 1093, 4, 0, 125.0, 25.0}, {105, 9654, 39, 32, 58.0, 58.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        {"Kane Williamson", "New Zealand", "Batsman", 22,
            {{167, 6942, 44, 13, 81.0, 47.0}, {87, 2464, 17, 0, 123.0, 33.0}, {98, 8675, 33, 32, 50.0, 55.0}}, {{0,0,0}, {0,0,0}, {0,0,0}}},
        {"Joe Root", "England", "Batsman", 66,
            {{171, 6522, 37, 16, 87.0, 48.0}, {32, 893, 5, 0, 126.0, 35.0}, {140, 11416, 60, 31, 56.0, 50.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        {"David Warner", "Australia", "Batsman", 31,
            {{161, 6932, 33, 22, 97.0, 45.0}, {103, 3067, 25, 1, 142.0, 33.0}, {112, 8786, 36, 26, 70.0, 45.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        {"Quinton de Kock", "South Africa", "Batsman", 12,
            {{155, 6770, 30, 21, 96.0, 45.0}, {80, 2277, 14, 0, 138.0, 36.0}, {54, 3300, 22, 6, 71.0, 39.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        {"KL Rahul", "India", "Batsman", 1,
            {{72, 2901, 17, 7, 87.0, 45.0}, {72, 2265, 22, 2, 139.0, 38.0}, {50, 2842, 14, 8, 53.0, 34.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        {"Jonny Bairstow", "England", "Batsman", 51,
            {{106, 3853, 16, 11, 103.0, 42.0}, {66, 1587, 8, 0, 137.0, 29.0}, {95, 5964, 26, 12, 58.0, 37.0}},{{0,0,0}, {0,0,0}, {0,0,0}}},
        // Top All-rounders
        {"Ben Stokes", "England", "Allrounder", 55,
            {{105, 3167, 21, 4, 95.0, 40.0}, {43, 585, 0, 0, 136.0, 21.0}, {102, 6217, 28, 13, 37.0, 36.0}},{{105, 74, 6.0}, {43, 26, 8.4}, {102, 197, 3.3}}},
        {"Shakib Al Hasan", "Bangladesh", "Allrounder", 75,
            {{247, 7384, 54, 9, 82.0, 37.0}, {122, 2382, 10, 0, 122.0, 24.0}, {66, 4454, 28, 5, 39.0, 39.0}},{{247, 317, 4.4}, {122, 146, 6.8}, {66, 233, 3.0}}},
        {"Ravindra Jadeja", "India", "Allrounder", 8,
            {{197, 2756, 13, 0, 86.0, 32.0}, {66, 457, 0, 0, 122.0, 24.0}, {72, 2894, 20, 3, 36.0, 36.0}},{{197, 220, 4.9}, {66, 53, 7.0}, {72, 275, 2.4}}},
        {"Hardik Pandya", "India", "Allrounder", 33,
            {{87, 1754, 10, 0, 114.0, 35.0}, {92, 1348, 3, 0, 144.0, 25.0}, {11, 532, 4, 0, 74.0, 31.0}},{{87, 78, 5.6}, {92, 73, 8.2}, {11, 17, 3.8}}},
        {"Glenn Maxwell", "Australia", "Allrounder", 32,
            {{136, 3895, 23, 2, 125.0, 35.0}, {102, 2271, 10, 0, 155.0, 30.0}, {7, 339, 2, 0, 41.0, 26.0}},{{136, 64, 5.6}, {102, 39, 7.8}, {7, 8, 4.2}}},
        {"Sam Curran", "England", "Allrounder", 58,
            {{31, 502, 1, 0, 95.0, 28.0}, {40, 380, 1, 0, 138.0, 19.0}, {24, 815, 2, 0, 54.0, 24.0}}, {{31, 41, 5.8}, {40, 49, 8.4}, {24, 47, 3.7}}},
        // Top Bowlers
        {"Jasprit Bumrah", "India", "Bowler", 93,
            {{89, 200, 0, 0, 80.0, 8.0}, {62, 50, 0, 0, 110.0, 6.0}, {36, 100, 0, 0, 30.0, 7.0}},{{89, 149, 4.6}, {62, 74, 6.6}, {36, 159, 2.7}}},
        {"Pat Cummins", "Australia", "Bowler", 30,
            {{88, 380, 0, 0, 70.0, 12.0}, {52, 50, 0, 0, 100.0, 8.0}, {64, 1190, 1, 0, 44.0, 16.0}},{{88, 141, 5.1}, {52, 55, 7.4}, {64, 269, 2.8}}},
        {"Shaheen Afridi", "Pakistan", "Bowler", 10,
            {{53, 180, 0, 0, 90.0, 8.0}, {52, 120, 0, 0, 130.0, 10.0}, {27, 250, 0, 0, 50.0, 15.0}}, {{53, 104, 5.0}, {52, 68, 7.8}, {27, 105, 3.1}}},
        {"Mitchell Starc", "Australia", "Bowler", 56,
            {{121, 500, 0, 0, 85.0, 10.0}, {58, 100, 0, 0, 120.0, 8.0}, {89, 1200, 0, 0, 55.0, 20.0}}, {{121, 236, 5.1}, {58, 73, 7.2}, {89, 349, 3.2}}},
        {"Trent Boult", "New Zealand", "Bowler", 18,
            {{114, 300, 0, 0, 75.0, 9.0}, {55, 80, 0, 0, 110.0, 7.0}, {78, 600, 0, 0, 45.0, 16.0}}, {{114, 211, 5.0}, {55, 62, 7.6}, {78, 317, 2.8}}},
        {"Kagiso Rabada", "South Africa", "Bowler", 25,
            {{106, 450, 0, 0, 82.0, 11.0}, {56, 90, 0, 0, 115.0, 9.0}, {62, 850, 1, 0, 48.0, 22.0}},{{106, 166, 5.1}, {56, 58, 8.3}, {62, 291, 3.4}}},
        {"Rashid Khan", "Afghanistan", "Bowler", 19,
            {{107, 800, 0, 0, 95.0, 18.0}, {92, 400, 0, 0, 140.0, 15.0}, {5, 50, 0, 0, 40.0, 12.0}},{{107, 183, 4.2}, {92, 132, 6.3}, {5, 34, 2.2}}},
        {"Mohammed Shami", "India", "Bowler", 11,
            {{101, 200, 0, 0, 65.0, 8.0}, {23, 10, 0, 0, 95.0, 5.0}, {64, 850, 0, 0, 40.0, 18.0}},{{101, 195, 5.6}, {23, 24, 9.2}, {64, 229, 3.3}}},
        {"Nathan Lyon", "Australia", "Bowler", 33,
            {{29, 50, 0, 0, 60.0, 6.0}, {0, 0, 0, 0, 0.0, 0.0}, {129, 530, 0, 0, 35.0, 12.0}},{{29, 29, 4.8}, {0, 0, 0.0}, {129, 530, 3.1}}},
        {"James Anderson", "England", "Bowler", 9,
            {{194, 273, 0, 0, 55.0, 7.0}, {19, 10, 0, 0, 80.0, 5.0}, {187, 1343, 1, 0, 25.0, 10.0}},{{194, 269, 4.9}, {19, 18, 7.8}, {187, 700, 2.8}}}};
    *count = sizeof(tempPlayers) / sizeof(tempPlayers[0]);
    for(int i = 0; i < *count; i++) {
        players[i] = tempPlayers[i];}}
// main part
int main() {
    struct Player players[25];
    int count = 0;
    initializePlayers(players, &count);
    printWelcomeMessage();
    int running = 1;
    while(running) {
        printMenu();
        int choice;
        if(scanf("%d", &choice) != 1) {
            printf("%sInvalid input! Please enter a number.\n%s", RED, RESET);
            while(getchar() != '\n');
            continue;}
        switch(choice) {
            case 1: {
                printf("\n%sSEARCH PLAYER BY NAME%s\n", GREEN, RESET);
                printf("Enter Player Name: ");
                getchar();
                char name[60];
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                if(strlen(name) == 0) {
                    printf("%sPlease enter a name to search.\n%s", YELLOW, RESET);
                    break;}
                int idx = searchByName(players, count, name);
                if(idx != -1) {
                    showPlayer(players[idx]);
                } else {
                    printf("\n%sPlayer '%s' not found!%s\n", RED, name, RESET);
                    printf("%sTry checking the spelling or search for:\n", CYAN, RESET);
                    printf("   • Virat Kohli\n   • Babar Azam\n   • Rohit Sharma\n   • Steve Smith\n");}
                break;}
            case 2: {
                printf("\n%sPLAYER COMPARISON MODE%s\n",BLUE, RESET);
                printf("Enter First Player Name: ");
                getchar();
                char name1[60], name2[60];
                fgets(name1, sizeof(name1), stdin);
                name1[strcspn(name1, "\n")] = '\0';
                printf("Enter Second Player Name: ");
                fgets(name2, sizeof(name2), stdin);
                name2[strcspn(name2, "\n")] = '\0';
                int idx1 = searchByName(players, count, name1);
                int idx2 = searchByName(players, count, name2);
                if(idx1 != -1 && idx2 != -1) {
                    comparePlayers(players[idx1], players[idx2]);}
                else {
                    printf("\n%sPlayer not found!%s\n", RED, RESET);
                    if(idx1 == -1) printf("   - '%s' not in database\n", name1);
                    if(idx2 == -1) printf("   - '%s' not in database\n", name2);}
                break;}
            case 3: {
                showICCRankings(players, count);
                break;}
            case 4: {
                running = 0;
                printGoodbye();
                break;}
            default: {
                printf("\n%sInvalid choice! Please select 1-4.%s\n", RED, RESET);
                break;}}
        if(running && choice != 3 && choice != 4) {
            printf("\n%sPress Enter to continue...%s", CYAN, RESET);
            getchar();
            getchar();
            printf("\n");}}
    return 0;
}
