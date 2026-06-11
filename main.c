#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

static void divider(void) {
    printf("  --------------------------------------------------\n");
}

static void menu(int day) {
    printf("\n");
    divider();
    printf("  VIT LIBRARY MANAGEMENT SYSTEM  [Day: %d]\n", day);
    divider();
    printf("  BOOKS\n");
    printf("   1. Add Book\n");
    printf("   2. Remove Book\n");
    printf("   3. Search Book\n");
    printf("   4. List All Books\n");
    divider();
    printf("  STUDENTS\n");
    printf("   5. Enroll Student\n");
    printf("   6. View Student\n");
    printf("   7. List All Students\n");
    divider();
    printf("  BORROW / RETURN\n");
    printf("   8. Issue Book\n");
    printf("   9. Return Book\n");
    divider();
    printf("  WAITLIST & FINES\n");
    printf("  10. View Waitlist\n");
    printf("  11. Process Next Waitlist\n");
    printf("  12. Pay Fine\n");
    printf("  13. Show All Fines\n");
    divider();
    printf("  14. Advance Day\n");
    printf("   0. Exit\n");
    divider();
    printf("  Choice: ");
}

static void seed(Library *lib) {
    printf("\n  Loading demo data...\n");

    library_add_book(lib, "ISBN001", "Introduction to Algorithms", "CLRS",            "CS",  3);
    library_add_book(lib, "ISBN002", "Clean Code",                 "Robert Martin",   "CS",  2);
    library_add_book(lib, "ISBN003", "Design Patterns",            "Gang of Four",    "CS",  2);
    library_add_book(lib, "ISBN004", "Computer Networks",          "Tanenbaum",       "CS",  3);
    library_add_book(lib, "ISBN005", "Operating Systems",          "Silberschatz",    "OS",  2);
    library_add_book(lib, "ISBN006", "C Programming Language",     "K & R",           "CS",  4);
    library_add_book(lib, "ISBN007", "Data Structures in C",       "Lipschutz",       "CS",  3);
    library_add_book(lib, "ISBN008", "Discrete Mathematics",       "Rosen",           "Math",2);

    library_add_student(lib, "25BCE0001", "Arjun Sharma",   4);
    library_add_student(lib, "22BCE0012", "Angel Priya",     3);
    library_add_student(lib, "25BCE2034", "Rohan Shah",    1);
    library_add_student(lib, "24BCE2134", "Talwiinder",     2);
    library_add_student(lib, "25BBS0002", "Hardik Jain",   1);

    printf("  Demo data loaded.\n");
}

int main(void) {
    Library lib;
    library_init(&lib);
    seed(&lib);

    int choice;
    char s1[100], s2[100];
    float fval;
    int   ival;

    while (1) {
        menu(lib.day);
        if (scanf("%d", &choice) != 1) break;
        getchar();
        printf("\n");

        switch (choice) {

        case 0:
            printf("  Goodbye!\n");
            library_free(&lib);
            return 0;

        /* ── Books ── */
        case 1:
            printf("  ISBN   : "); fgets(s1, 20,  stdin); s1[strcspn(s1,"\n")] = 0;
            printf("  Title  : "); fgets(s2, 100, stdin); s2[strcspn(s2,"\n")] = 0;
            {
                char auth[60], gen[30];
                printf("  Author : "); fgets(auth, 60, stdin); auth[strcspn(auth,"\n")] = 0;
                printf("  Genre  : "); fgets(gen,  30, stdin); gen[strcspn(gen,"\n")]   = 0;
                printf("  Copies : "); scanf("%d", &ival); getchar();
                library_add_book(&lib, s1, s2, auth, gen, ival);
            }
            break;

        case 2:
            printf("  Title to remove: "); fgets(s1, 100, stdin); s1[strcspn(s1,"\n")] = 0;
            library_remove_book(&lib, s1);
            break;

        case 3:
            printf("  Title to search: "); fgets(s1, 100, stdin); s1[strcspn(s1,"\n")] = 0;
            library_search_book(&lib, s1);
            break;

        case 4:
            library_list_books(&lib);
            break;

        /* ── Students ── */
        case 5:
            printf("  Student ID : "); fgets(s1, 20, stdin); s1[strcspn(s1,"\n")] = 0;
            printf("  Name       : "); fgets(s2, 60, stdin); s2[strcspn(s2,"\n")] = 0;
            printf("  Year (1-4) : "); scanf("%d",  &ival); getchar();
            library_add_student(&lib, s1, s2, ival);
            break;

        case 6:
            printf("  Student ID: "); fgets(s1, 20, stdin); s1[strcspn(s1,"\n")] = 0;
            library_view_student(&lib, s1);
            break;

        case 7:
            library_list_students(&lib);
            break;

        /* ── Borrow / Return ── */
        case 8:
            printf("  Student ID  : "); fgets(s1, 20,  stdin); s1[strcspn(s1,"\n")] = 0;
            printf("  Book Title  : "); fgets(s2, 100, stdin); s2[strcspn(s2,"\n")] = 0;
            library_issue_book(&lib, s1, s2);
            break;

        case 9:
            printf("  Student ID  : "); fgets(s1, 20, stdin); s1[strcspn(s1,"\n")] = 0;
            printf("  Book ISBN   : "); fgets(s2, 20, stdin); s2[strcspn(s2,"\n")] = 0;
            library_return_book(&lib, s1, s2);
            break;

        /* ── Waitlist & Fines ── */
        case 10:
            library_show_waitlist(&lib);
            break;

        case 11:
            library_process_waitlist(&lib);
            break;

        case 12:
            printf("  Student ID : "); fgets(s1, 20, stdin); s1[strcspn(s1,"\n")] = 0;
            printf("  Amount     : Rs "); scanf("%f", &fval); getchar();
            library_pay_fine(&lib, s1, fval);
            break;

        case 13:
            library_show_fines(&lib);
            break;

        /* ── Time ── */
        case 14:
            printf("  Days to advance: "); scanf("%d", &ival); getchar();
            library_advance_day(&lib, ival);
            break;

        default:
            printf("  Invalid choice. Try again.\n");
        }
    }

    library_free(&lib);
    return 0;
}
