# Media Library Directory Management (OS Case Study)

## 1. Project Overview
This project implements the **"Media Library Directory Management"** case study using **C system calls**.

The program simulates how a media company securely manages a media repository by:

- Creating a main directory `MediaLibrary/`
- Creating category folders: `Movies/`, `Songs/`, `Books/`
- Setting **staff-only access** (owner + staff group)
- Navigating across folders using `chdir()`
- Creating placeholder files for new content
- Removing outdated records (`Books/`) as maintenance
- Printing verification logs for **permissions and ownership**

## 2. Problem Statement Requirements (Summary)
You were asked to:

1. Create a `MediaLibrary` directory using `mkdir`.
2. Inside it, create `Movies`, `Songs`, `Books` folders.
3. Assign ownership of `MediaLibrary` to the librarian using `chown`.
4. Restrict folder access to staff only using `chmod`.
5. Navigate to `Movies` using `chdir` and add a placeholder file.
6. Navigate to `Songs` and simulate adding an album.
7. Remove the `Books` folder using `rmdir`.
8. Confirm updated directory tree and ownership details.

## 3. How This Program Implements Each Step
This section maps the requirement steps to the program behavior.

### Step 1: Create `MediaLibrary/`
- Uses `mkdir("MediaLibrary", 0770)`
- Then enforces permissions/ownership using `chmod()` and `chown()`

### Step 2: Create category folders
- Uses `mkdir()` to create:
  - `Movies/`
  - `Songs/`
  - `Books/`

### Step 3: Assign ownership (`chown`)
- The program treats the **current user** as the librarian (owner).
- The group is set to `staff` (if the `staff` group exists on the system).

### Step 4: Restrict access to staff only (`chmod`)
The program applies **group-based access** (staff-only style):

- Directories: `0770`
  - owner: full access (rwx)
  - group (staff): full access (rwx)
  - others: no access (---)

- Files: `0660`
  - owner: read/write
  - group (staff): read/write
  - others: no access

This ensures **non-staff users (others)** cannot access the repository.

### Step 5: Navigate to `Movies/` and create a placeholder file
- `chdir("Movies")`
- Creates `new_release.txt` using `open()` + `write()`

### Step 6: Navigate to `Songs/` and simulate adding an album
- `chdir("Songs")`
- Creates `album.txt` using `open()` + `write()`

### Step 7: Remove `Books/` as outdated records
To demonstrate correct removal:

1. The program creates a file inside Books:
   - `Books/book.txt`
2. Then removes the file using `unlink()`
3. Finally removes the empty directory using `rmdir("Books")`

### Step 8: Verification (tree + ownership/permission details)
The program prints:

- Final directory listing using `opendir()` + `readdir()`
- Ownership and permission bits using `stat()`:
  - owner username + uid
  - group name + gid
  - mode (e.g., `0770`, `0660`)

## 4. Project Files
- `media_library.c`
  - Main source code

- `media_library_new`
  - Compiled executable (created after build)

- `MediaLibrary/`
  - Output directory created by running the program

## 5. Build & Run Instructions (Commands Explained)
Run these commands from the project root folder.

### 5.1 (Optional) Clean previous output
If you already ran the program and want a clean run:

```bash
rm -rf MediaLibrary
```

### 5.2 Compile
```bash
gcc -Wall -Wextra -o media_library_new media_library.c
```

#### Meaning of each part
- `gcc`
  - GNU C Compiler

- `-Wall`
  - Enables common and useful compiler warnings (helps catch bugs early)

- `-Wextra`
  - Enables additional warnings beyond `-Wall` (more strict checks)

- `-o media_library_new`
  - Names the output executable as `media_library_new`

- `media_library.c`
  - The input C source file

### 5.3 Run
```bash
./media_library_new
```

## 6. How to Verify Permissions/Ownership Manually (For Screenshots)
After running the program, you can verify the directory tree and permissions using:

### Show directory permissions
```bash
ls -ld MediaLibrary MediaLibrary/Movies MediaLibrary/Songs
```

### Show file permissions
```bash
ls -l MediaLibrary/Movies MediaLibrary/Songs
```

Expected (example):

- Directories should show something like `drwxrwx---` (0770)
- Files should show something like `-rw-rw----` (0660)

## 7. Expected Program Output (What you should see)
During execution, you should see logs like:

- `[CREATED] Directory: MediaLibrary`
- `[SECURE] Permissions & ownership set for ...`
- `[INFO] <path> | owner=<user>(uid) group=staff(gid) mode=0770/0660`
- `[FILE] Created: new_release.txt`
- `[FILE] Created: album.txt`
- `[REMOVED] Books directory successfully`
- Final contents show only `Movies` and `Songs`

## 8. Troubleshooting
### 8.1 `gcc: command not found`
Install Xcode Command Line Tools (macOS):

```bash
xcode-select --install
```

### 8.2 "Directory already exists" messages
This happens if `MediaLibrary/` already exists from a previous run. Clean and run again:

```bash
rm -rf MediaLibrary
./media_library_new
```

### 8.3 Group is not `staff`
On macOS, `staff` usually exists. If not, the program falls back to your current group.

