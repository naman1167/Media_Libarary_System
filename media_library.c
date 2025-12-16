/**
 * media_library.c
 *
 * Media Library Directory Management System
 * Operating Systems Case Study
 *
 * Functionality Implemented:
 * - Create MediaLibrary directory
 * - Create Movies, Songs, Books subdirectories
 * - Assign ownership & permissions (700)
 * - Navigate directories using chdir()
 * - Create placeholder files
 * - Remove outdated Books directory using rmdir()
 * - List final directory structure
 *
 * NOTE:
 * - Current system user is treated as "librarian"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
 #include <pwd.h>
 #include <grp.h>

// Color codes for terminal output
#define RESET  "\033[0m"
#define GREEN  "\033[32m"
#define RED    "\033[31m"
#define BLUE   "\033[34m"
#define YELLOW "\033[33m"

/* Create directory with secure permissions */
void create_directory(const char *name) {
    if (mkdir(name, 0770) == -1) {
        if (errno == EEXIST) {
            printf(YELLOW "[INFO] Directory '%s' already exists\n" RESET, name);
        } else {
            perror(RED "[ERROR] mkdir failed" RESET);
            exit(EXIT_FAILURE);
        }
    } else {
        printf(GREEN "[CREATED] Directory: %s\n" RESET, name);
    }
}

/* Set ownership and permissions */
void secure_directory(const char *path, uid_t uid, gid_t gid) {
    if (chmod(path, (mode_t)0770) == -1) {
        perror(RED "[ERROR] chmod failed" RESET);
    }

    if (chown(path, uid, gid) == -1) {
        perror(RED "[ERROR] chown failed" RESET);
    } else {
        printf(GREEN "[SECURE] Permissions & ownership set for %s\n" RESET, path);
    }
}

/* Create a placeholder file */
void create_file(const char *filename, const char *content, uid_t uid, gid_t gid) {
    int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0660);
    if (fd == -1) {
        perror(RED "[ERROR] File creation failed" RESET);
        return;
    }

    write(fd, content, strlen(content));

    if (fchmod(fd, (mode_t)0660) == -1) {
        perror(RED "[ERROR] fchmod failed" RESET);
    }
    if (fchown(fd, uid, gid) == -1) {
        perror(RED "[ERROR] fchown failed" RESET);
    }
    close(fd);

    printf(BLUE "[FILE] Created: %s\n" RESET, filename);
}

void print_path_info(const char *path) {
    struct stat st;
    if (stat(path, &st) == -1) {
        perror(RED "[ERROR] stat failed" RESET);
        return;
    }

    struct passwd *pw = getpwuid(st.st_uid);
    struct group *gr = getgrgid(st.st_gid);

    const char *user = pw ? pw->pw_name : "?";
    const char *group = gr ? gr->gr_name : "?";

    printf(YELLOW "[INFO] %s | owner=%s(%u) group=%s(%u) mode=%04o\n" RESET,
           path,
           user, (unsigned)st.st_uid,
           group, (unsigned)st.st_gid,
           (unsigned)(st.st_mode & 07777));
}

/* List directory contents */
void list_directory(const char *path) {
    DIR *dir = opendir(path);
    struct dirent *entry;

    if (!dir) {
        perror(RED "[ERROR] opendir failed" RESET);
        return;
    }

    printf(YELLOW "\nContents of %s:\n" RESET, path);
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") && strcmp(entry->d_name, "..")) {
            printf("  - %s\n", entry->d_name);
        }
    }
    closedir(dir);
}

int main() {
    char cwd[1024];
    uid_t librarian_uid = getuid();
    gid_t staff_gid = getgid();
    struct group *staff = getgrnam("staff");
    if (staff) {
        staff_gid = staff->gr_gid;
    }

    printf("\n====== Media Library Directory Management ======\n\n");

    /* STEP 1: Create MediaLibrary */
    create_directory("MediaLibrary");
    secure_directory("MediaLibrary", librarian_uid, staff_gid);
    print_path_info("MediaLibrary");

    chdir("MediaLibrary");
    getcwd(cwd, sizeof(cwd));
    printf("[NAVIGATED] %s\n\n", cwd);

    /* STEP 2: Create Movies, Songs, Books */
    create_directory("Movies");
    secure_directory("Movies", librarian_uid, staff_gid);
    print_path_info("Movies");

    create_directory("Songs");
    secure_directory("Songs", librarian_uid, staff_gid);
    print_path_info("Songs");

    create_directory("Books");
    secure_directory("Books", librarian_uid, staff_gid);
    print_path_info("Books");
    chdir("Books");
    create_file("book.txt", "Outdated Book Placeholder\n", librarian_uid, staff_gid);
    print_path_info("book.txt");
    chdir("..");

    /* STEP 3: Navigate into Movies & add placeholder file */
    chdir("Movies");
    create_file("new_release.txt", "Upcoming Movie Placeholder\n", librarian_uid, staff_gid);
    print_path_info("new_release.txt");
    chdir("..");

    /* STEP 4: Navigate into Songs & simulate album */
    chdir("Songs");
    create_file("album.txt", "Album: Greatest Hits\n", librarian_uid, staff_gid);
    print_path_info("album.txt");
    chdir("..");

    /* STEP 5: Remove Books directory (outdated records) */
    printf("\n[MAINTENANCE] Removing outdated Books directory...\n");
    if (unlink("Books/book.txt") == -1) {
        perror(RED "[ERROR] Failed to remove Books/book.txt" RESET);
    }
    if (rmdir("Books") == -1) {
        perror(RED "[ERROR] Failed to remove Books directory" RESET);
    } else {
        printf(GREEN "[REMOVED] Books directory successfully\n" RESET);
    }

    /* STEP 6: Final verification */
    list_directory(".");
    print_path_info(".");
    print_path_info("Movies");
    print_path_info("Songs");

    chdir("..");
    print_path_info("MediaLibrary");
    printf("\n====== Project Execution Completed Successfully ======\n");

    return 0;
}
