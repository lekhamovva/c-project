Library Book Catalog & Borrowing System

Explanation of the Code

The Library Book Catalog & Borrowing System is a C program designed to manage book records in a library. It allows users to add books, search for books, issue and return books, and sort the book catalog.

1. Header Files

- `stdio.h` – Used for input and output operations.
- `stdlib.h` – Used for functions like `exit()`.
- `string.h` – Used for string handling operations.

`#define MAX 100` sets the maximum number of books that can be stored in the library to 100.

2. Structure

The `struct Book` is used to store the details of each book. It contains Book ID, Title, Author, Category, Total Copies, and Available Copies.

The array `books[MAX]` stores the book records, and the variable `count` keeps track of the total number of books added.

3. Functions Used

- **readText():** Reads text input from the user, including spaces, using `fgets()`.
- **readNumber():** Reads numerical input and uses `sscanf()` to check whether the input is a valid number. It returns -1 if the input is invalid.
- **findBook():** Searches for a book using its ID and returns its position. If the book is not found, it returns -1.
- **showBook():** Displays the details of a particular book.
- **showAll():** Displays all the books stored in the library.
- **addBook():** Adds a new book to the catalog. It checks for duplicate IDs and ensures that the total copies are greater than zero.
- **searchById():** Searches for a book using its unique ID.
- **searchByText():** Searches for books using their title or author's name with the help of `strstr()`.
- **issueBook():** Issues a book and decreases the available copies by one. It also checks whether copies are available.
- **returnBook():** Returns a book and increases the available copies by one without exceeding the total copies.
- **sortBooks():** Sorts books alphabetically by title or by available copies using the Bubble Sort technique.

4. Main Function

The `main()` function displays a menu containing different library operations. The user selects an option from 0 to 9.

A `switch` statement is used to perform the selected operation, while a `do-while` loop repeatedly displays the menu until the user selects 0 to exit the program.

5. Sorting Technique

The program uses Bubble Sort to arrange books.

- **Sort by Title:** Arranges books in alphabetical order using `strcmp()`.
- **Sort by Availability:** Arranges books from highest to lowest available copies.

Conclusion

This program demonstrates the use of structures, arrays, functions, loops, conditional statements, and string handling in C. It provides a simple and effective way to maintain library records and manage book borrowing and returning operations.
