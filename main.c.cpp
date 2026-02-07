// simple_scheduler_commented.c
// Ye file simple makeup class scheduler ka short version hai
// Har line se pehle Hinglish mein comment diya hua hai

// Standard input/output ke functions ke liye include kar rahe hain
#include <stdio.h>
// Strings handle karne ke liye include kar rahe hain
#include <string.h>

// Kitne floors use karne hain (5)
#define FLOORS 5
// Har floor mein kitne rooms (10)
#define ROOMS 10
// Class name ka maximum length
#define NAME_LEN 50
// Jis file mein data save/load hoga
#define DATAFILE "simple_schedule.txt"

// Ye function sab rooms ko empty set karega (initialization)
void init(char classes[FLOORS][ROOMS][NAME_LEN]);
// Ye function class add/update karne ka kaam karega
void add_class(char classes[FLOORS][ROOMS][NAME_LEN]);
// Ye function class remove karega (room ko empty karega)
void remove_class(char classes[FLOORS][ROOMS][NAME_LEN]);
// Ye function ek floor ka schedule print karega
void view_floor(char classes[FLOORS][ROOMS][NAME_LEN]);
// Ye function current data ko file mein save karega
void save_file(char classes[FLOORS][ROOMS][NAME_LEN]);
// Ye function file se data load karega
void load_file(char classes[FLOORS][ROOMS][NAME_LEN]);
// Ye helper function input buffer clear karne ke liye hai
void clear_input();
 


// Program start
int main() {
	
    // classes 3D array jisme hum store karenge: floor, room, name
    char classes[FLOORS][ROOMS][NAME_LEN];
    // user choice store karne ke liye
    int choice;
    // Sab rooms ko empty initialize karo
    init(classes);
    // Welcome message print karo
    printf("Simple Makeup Class Scheduler (5 floors x 10 rooms)\n");
    // Infinite loop for menu
    while (1) {
        // Menu options dikhate hain
        printf("\nMenu:\n");
        printf("1) Add/Update class\n");
        printf("2) Remove class\n");
        printf("3) View floor schedule\n");
        printf("4) Save to file\n");
        printf("5) Load from file\n");
        printf("0) Exit\n");
        printf("Choose: ");
        // User se choice pucho (integer)
        if (scanf("%d", &choice) != 1) {
            // Agar input galat ho to buffer clear karo aur repeat karo
            clear_input();
            printf("Invalid input.\n");
            continue;
        }
        // scanf ke baad newline hata do
        clear_input();
        // Agar user 0 bole to program exit
        if (choice == 0) break;
        // Choice ke hisaab se functions call karo
        else if (choice == 1) add_class(classes);
        else if (choice == 2) remove_class(classes);
        else if (choice == 3) view_floor(classes);
        else if (choice == 4) save_file(classes);
        else if (choice == 5) load_file(classes);
        else printf("Unknown choice.\n");
    }
    // Program ending message
    printf("Goodbye!\n");
    return 0;
}

// Init function: sab rooms ko empty string set karega
void init(char classes[FLOORS][ROOMS][NAME_LEN]) {
    // Loop har floor ke liye
    for (int f = 0; f < FLOORS; f++)
        // Loop har room ke liye
        for (int r = 0; r < ROOMS; r++)
            // Empty string lagao (first char ko null)
            classes[f][r][0] = '\0';
}

// Add or update class name at given floor and room
void add_class(char classes[FLOORS][ROOMS][NAME_LEN]) {
    // Local variables floor, room and temporary name buffer
    int f, r;
    char name[NAME_LEN];
    // Pucho floor number (1-based for user)
    printf("Enter floor (1-%d): ", FLOORS);
    // Read floor; agar fail ho to clear and return
    if (scanf("%d", &f) != 1) { clear_input(); printf("Invalid.\n"); return; }
    // Pucho room number
    printf("Enter room (1-%d): ", ROOMS);
    if (scanf("%d", &r) != 1) { clear_input(); printf("Invalid.\n"); return; }
    // scanf ke baad newline hatao
    clear_input();
    // Range check kar lo
    if (f < 1 || f > FLOORS || r < 1 || r > ROOMS) { printf("Out of range.\n"); return; }
    // User se class name line ke roop me lo
    printf("Enter class name (single line): ");
    if (fgets(name, NAME_LEN, stdin) == NULL) return;
    // fgets se aane wali newline ko trim karo
    name[strcspn(name, "\n")] = '\0';
    // Agar empty name diya to cancel karo
    if (strlen(name) == 0) { printf("Empty name, cancelled.\n"); return; }
    // Naam array me copy karo (safe)
    strncpy(classes[f-1][r-1], name, NAME_LEN-1);
    // Ensure null termination
    classes[f-1][r-1][NAME_LEN-1] = '\0';
    // Confirmation message
    printf("Saved '%s' at Floor %d Room %d.\n", classes[f-1][r-1], f, r);
}

// Remove class: set the room string to empty
void remove_class(char classes[FLOORS][ROOMS][NAME_LEN]) {
    // Local floor and room variables
    int f, r;
    // Ask floor
    printf("Enter floor (1-%d): ", FLOORS);
    if (scanf("%d", &f) != 1) { clear_input(); printf("Invalid.\n"); return; }
    // Ask room
    printf("Enter room (1-%d): ", ROOMS);
    if (scanf("%d", &r) != 1) { clear_input(); printf("Invalid.\n"); return; }
    // Clear leftover newline
    clear_input();
    // Range check
    if (f < 1 || f > FLOORS || r < 1 || r > ROOMS) { printf("Out of range.\n"); return; }
    // Make the first char null -> empty string
    classes[f-1][r-1][0] = '\0';
    // Confirmation
    printf("Cleared Floor %d Room %d.\n", f, r);
}

// View all 10 rooms of a floor
void view_floor(char classes[FLOORS][ROOMS][NAME_LEN]) {
    // Local floor variable
    int f;
    // Ask which floor to view
    printf("Enter floor to view (1-%d): ", FLOORS);
    if (scanf("%d", &f) != 1) { clear_input(); printf("Invalid.\n"); return; }
    // Clear newline from input buffer
    clear_input();
    // Range check
    if (f < 1 || f > FLOORS) { printf("Out of range.\n"); return; }
    // Print header
    printf("Floor %d schedule:\n", f);
    // Loop through rooms and print each
    for (int r = 0; r < ROOMS; r++) {
        // If empty string then show (empty)
        if (classes[f-1][r][0] == '\0') printf(" Room %2d: (empty)\n", r+1);
        // Else print the class name
        else printf(" Room %2d: %s\n", r+1, classes[f-1][r]);
    }
}

// Save occupied rooms to a simple text file
void save_file(char classes[FLOORS][ROOMS][NAME_LEN]) {
    // Open file for writing
    FILE *fp = fopen(DATAFILE, "w");
    // If fopen fails, perror prints reason
    if (!fp) { perror("fopen"); return; }
    // Loop all floors and rooms
    for (int f = 0; f < FLOORS; f++)
        for (int r = 0; r < ROOMS; r++)
            // Only save non-empty entries
            if (classes[f][r][0] != '\0')
                // Write floor room name in one line
                fprintf(fp, "%d %d %s\n", f+1, r+1, classes[f][r]);
    // Close file
    fclose(fp);
    // Inform user
    printf("Saved to %s\n", DATAFILE);
}

// Load file saved by save_file (simple format)
void load_file(char classes[FLOORS][ROOMS][NAME_LEN]) {
    // Open file for reading
    FILE *fp = fopen(DATAFILE, "r");
    // If file not exists, inform and return
    if (!fp) { printf("No file found (%s)\n", DATAFILE); return; }
    // Clear existing data first
    init(classes);
    // Temporary variables for reading
    int f, r;
    char name[NAME_LEN];
    // Read until EOF: first read two integers (floor,room)
    while (fscanf(fp, "%d %d", &f, &r) == 2) {
        // Then read rest of line as name
        if (fgets(name, NAME_LEN, fp) == NULL) break;
        // fgets will include a leading space (because previous fscanf stopped at space)
        // Remove leading spaces
        while (name[0] == ' ') memmove(name, name+1, strlen(name));
        // Trim newline
        name[strcspn(name, "\n")] = '\0';
        // Range check and copy into array
        if (f >= 1 && f <= FLOORS && r >= 1 && r <= ROOMS)
            strncpy(classes[f-1][r-1], name, NAME_LEN-1);
    }
    // Close file
    fclose(fp);
    // Inform user
    printf("Loaded from %s\n", DATAFILE);
}

// Clear leftover input including newline from stdin
void clear_input() {
    // Read characters until newline or EOF to clean buffer
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}


