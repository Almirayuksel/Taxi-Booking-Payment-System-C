#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_BOOKS 500
#define MAX_STR 100
#define DATA_FILE "library.txt"

int    bookID[MAX_BOOKS];
char   bookName[MAX_BOOKS][MAX_STR];
char   authorName[MAX_BOOKS][MAX_STR];
char   gender[MAX_BOOKS][MAX_STR];
int    pubYear[MAX_BOOKS];
int    pages[MAX_BOOKS];
double price[MAX_BOOKS];

int bookCount = 0;
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void readLine(const char *prompt, char *out, int maxLen) {
    printf("%s", prompt);
    if (fgets(out, maxLen, stdin) == NULL) {
        out[0] = '\0';
        return;
    }
 


   out[strcspn(out, "\n")] = '\0';

    while (out[0] == ' ' || out[0] == '\t') {
        memmove(out, out + 1, strlen(out));
    }
    while (strlen(out) > 0) {
        char last = out[strlen(out) - 1];
        if (last == ' ' || last == '\t') out[strlen(out) - 1] = '\0';
        else break;
    }
}

int equalsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return (*a == '\0' && *b == '\0');
}

int compareIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return (ca - cb);
        a++; b++;
    }
   



 return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}
int findIndexByID(int id) {
    int i;
 for (i = 0; i < bookCount; i++) {
      if (bookID[i] == id) return i;
    }
    return -1;
}
void saveToFile() {
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("Error: Cannot open file to save.\n");
        return;
    }
    for (i = 0; i < bookCount; i++) {
        fprintf(fp, "%d|%s|%s|%s|%d|%d|%.2f\n",
                bookID[i], bookName[i], authorName[i], gender[i],
                pubYear[i], pages[i], price[i]);
    } fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen(DATA_FILE, "r");
    char line[600];
    bookCount = 0;
  if (fp == NULL) {
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (bookCount >= MAX_BOOKS) break;

        line[strcspn(line, "\n")] = '\0';
        char *token = strtok(line, "|");
      
  if (!token) continue;
        bookID[bookCount] = atoi(token);
 token = strtok(NULL, "|");
     
   if (!token) continue;
        strncpy(bookName[bookCount], token, MAX_STR);
        bookName[bookCount][MAX_STR - 1] = '\0';

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(authorName[bookCount], token, MAX_STR);
        authorName[bookCount][MAX_STR - 1] = '\0';

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(gender[bookCount], token, MAX_STR);
        gender[bookCount][MAX_STR - 1] = '\0';

        token = strtok(NULL, "|");
        if (!token) continue;
        pubYear[bookCount] = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        pages[bookCount] = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        price[bookCount] = atof(token);

        bookCount++;
    }

    fclose(fp);
}

void printBookRow(int i) {
    printf("ID: %d\n", bookID[i]);
    printf("Book Name: %s\n", bookName[i]);
    printf("Author: %s\n", authorName[i]);
    printf("Gender: %s\n", gender[i]);
    printf("Year: %d\n", pubYear[i]);
    printf("Pages: %d\n", pages[i]);
    printf("Price: %.2f\n", price[i]);
    printf("------------\n");
}
void buildIndex(int idx[]) {
    int i;
    for (i = 0; i < bookCount; i++) idx[i] = i;
}

void sortIndexByName(int idx[]) {
    int i, j, temp;
    for (i = 0; i < bookCount - 1; i++) {
        for (j = 0; j < bookCount - 1 - i; j++) {
            if (compareIgnoreCase(bookName[idx[j]], bookName[idx[j + 1]]) > 0) {
                temp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = temp;
            }
        }
    }
}

void sortIndexByPrice(int idx[]) {
    int i, j, temp;
    for (i = 0; i < bookCount - 1; i++) {
        for (j = 0; j < bookCount - 1 - i; j++) {
            if (price[idx[j]] > price[idx[j + 1]]) {
                temp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = temp;
            }
        }
    }
}
void addNewBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    int id, year, pg;
    double pr;
    char bName[MAX_STR], aName[MAX_STR], gen[MAX_STR];


    while (1) {
        printf("Enter Book ID (unique, positive integer): ");
        if (scanf("%d", &id) != 1) {
            printf("Invalid input. Try again.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (id <= 0) {
            printf("Book ID must be > 0.\n");
            continue;
        }
        if (findIndexByID(id) != -1) {
            printf("This Book ID already exists. Try another.\n");
            continue;
        }
        break;
    }

    while (1) {
        readLine("Enter Book Name: ", bName, MAX_STR);
        if (strlen(bName) == 0) printf("Book Name cannot be empty.\n");
        else break;
    }

    while (1) {
        readLine("Enter Author Name: ", aName, MAX_STR);
        if (strlen(aName) == 0) printf("Author Name cannot be empty.\n");
        else break;
    }

    while (1) {
        readLine("Enter Gender: ", gen, MAX_STR);
        if (strlen(gen) == 0) printf("Gender cannot be empty.\n");
        else break;
    }
    while (1) {
        printf("Enter Publication Year (1000-2025): ");
        if (scanf("%d", &year) != 1) {
            printf("Invalid input. Try again.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (year < 1000 || year > 2025) {
            printf("Year must be between 1000 and 2025.\n");
            continue;
        }
        break;
    }
    while (1) {
        printf("Enter Number of Pages (>0): ");
        if (scanf("%d", &pg) != 1) {
            printf("Invalid input. Try again.\n");
            clearInputBuffer();
            continue;
        }
     


   clearInputBuffer();

        if (pg <= 0) {
            printf("Pages must be > 0.\n");
            continue;
        }
        break;
    }
    while (1) {
        printf("Enter Price (>0): ");
        if (scanf("%lf", &pr) != 1) {
            printf("Invalid input. Try again.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (pr <= 0) {
            printf("Price must be > 0.\n");
            continue;
        }
        break;
    }

    bookID[bookCount] = id;
    strncpy(bookName[bookCount], bName, MAX_STR);
    strncpy(authorName[bookCount], aName, MAX_STR);
    strncpy(gender[bookCount], gen, MAX_STR);
    pubYear[bookCount] = year;
    pages[bookCount] = pg;
    price[bookCount] = pr;

    bookName[bookCount][MAX_STR - 1] = '\0';
    authorName[bookCount][MAX_STR - 1] = '\0';
    gender[bookCount][MAX_STR - 1] = '\0';

    bookCount++;
  saveToFile();
    printf("Book added successfully!\n");
}

void displayAllBooksSorted() {
    if (bookCount == 0) {
        printf("No books to display.\n");
        return;
    }

    int choice;
    int idx[MAX_BOOKS];

    printf("\nDisplay All Books (Sorted Output)\n");
    printf("1) Sort by Book Name (A-Z)\n");
    printf("2) Sort by Price (Low -> High)\n");
    printf("Choose: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    buildIndex(idx);

    if (choice == 1) sortIndexByName(idx);
    else if (choice == 2) sortIndexByPrice(idx);
    else {
        printf("Invalid choice.\n");
        return;
    }

    printf("\n----- BOOK LIST -----\n");
    for (int k = 0; k < bookCount; k++) {
        printBookRow(idx[k]);
    }
}

void listBooksByAuthor() {
    if (bookCount == 0) {
        printf("No books in the system.\n");
        return;
    }

    char searchAuthor[MAX_STR];
    int found = 0;

    readLine("Enter Author Name to search (case-insensitive): ", searchAuthor, MAX_STR);
    if (strlen(searchAuthor) == 0) {
        printf("Author name cannot be empty.\n");
        return;
    }

    printf("\nBooks by '%s':\n", searchAuthor);
    printf("-------------\n");

    for (int i = 0; i < bookCount; i++) {
        if (equalsIgnoreCase(authorName[i], searchAuthor)) {
            printBookRow(i);
            found = 1;
        }
    }

    if (!found) {
        printf("Warning: No books found for this author.\n");
    }
}

void searchBookByID() {
    if (bookCount == 0) {
        printf("No books in the system.\n");
        return;
    }

    int id;
    printf("Enter Book ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = findIndexByID(id);
    if (idx == -1) {
        printf("Error: Book with ID %d not found.\n", id);
    } else {
        printf("\nBook found:\n");
        printf("--------------------------\n");
        printBookRow(idx);
    }
}

void deleteBookByID() {
    if (bookCount == 0) {
        printf("No books to delete.\n");
        return;
    }

    int id;
    printf("Enter Book ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = findIndexByID(id);
    if (idx == -1) {
        printf("Error: Book with ID %d not found.\n", id);
        return;
    }

    /* Shift everything left from idx */
    for (int i = idx; i < bookCount - 1; i++) {
        bookID[i] = bookID[i + 1];
        strcpy(bookName[i], bookName[i + 1]);
        strcpy(authorName[i], authorName[i + 1]);
        strcpy(gender[i], gender[i + 1]);
        pubYear[i] = pubYear[i + 1];
        pages[i] = pages[i + 1];
        price[i] = price[i + 1];
    }

    bookCount--;
    saveToFile();
    printf("Book deleted successfully.\n");
}

void displayTotalBooks() {
    printf("Total number of books: %d\n", bookCount);
}

void showMenu() {
    printf("\n===== Advanced E-Library Management System =====\n");
    printf("1. Add a New Book\n");
    printf("2. Display All Books (Sorted)\n");
    printf("3. List All Books of a Given Author\n");
    printf("4. Search for a Book by ID\n");
    printf("5. Delete a Book by ID\n");
    printf("6. Display Total Number of Books\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}


int main() {
    int choice;

    loadFromFile();

    while (1) {
        showMenu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (choice == 1) addNewBook();
        else if (choice == 2) displayAllBooksSorted();
        else if (choice == 3) listBooksByAuthor();
        else if (choice == 4) searchBookByID();
        else if (choice == 5) deleteBookByID();
        else if (choice == 6) displayTotalBooks();
        else if (choice == 0) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid option. Try again.\n");
        }
    }
  return 0;   
}
