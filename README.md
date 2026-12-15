LIBRARY MANAGEMENT SYSTEM

A console based LIBRARY MANAGEMENT SYSTEM developed in C++
The system supports book inventory management, member registration, book issuing and returning, searching and persistent data storage using files.

📃 FEATURES

1. Book Management

         Add new books
         Display all books
         Search books by:
                Title
                Author
                ISBN
                Book ID
         Update book details
         Delete books
2. Member Management
 
         Register new members
         Display all registered members
         View member information
         Transaction Management
         Issue books to members
         Return borrowed books
         Track borrowed books for each member
         Check book availability
3. Data Persistence
   
       Automatically saves data to files
       Loads saved data when the program starts
             Uses:
                  books.dat
                  members.dat
Technologies Used

       C++
       Object-Oriented Programming (OOP)
       File Handling (fstream)
       STL Containers (vector)
       Algorithms (find, find_if, transform)
Class Structure

1. Book Class

       Stores information about a book.

       Attributes:

          ID
          Title
          Author
          ISBN
          Genre
          Publication Year
          Total Copies
          Available Copies

       Methods:

           isAvailable()
           display()
2. Member Class

       Stores member details.

       Attributes:

                 Member ID
                 Name
                 Contact
                 Borrowed Book IDs

       Methods:

                display()
3. Library Class

       Main controller of the application.

       Responsibilities:

                       Managing books
                       Managing members
                       Handling book transactions
                       Saving/loading data
                       Providing menu-driven user interaction

How to Compile and Run

Using g++

    Compile:

          g++ library_management_system.cpp -o library

    Run:

       ./library
On Windows

    Compile:

           g++ library_management_system.cpp -o library.exe

    Run:

        library.exe
The Main Menu

<img width="385" height="450" alt="image" src="https://github.com/user-attachments/assets/88781003-c4e0-4e2f-b831-17277b4d75ab" />


Data Storage Format

    1. books.dat
       Stores:

             Book ID
             Title
             Author
             ISBN
             Genre
             Year
             Total Copies
             Available Copies
             
    2. members.dat
        Stores:

              Member ID
              Name
              Contact
              Number of Borrowed Books
              Borrowed Book IDs
OOP Concepts Implemented

    Classes and Objects
    Encapsulation
    Constructors
    Member Functions
    Data Abstraction
    Composition (Library contains Books and Members)
    
Validation Features

      Prevents issuing unavailable books
      Prevents borrowing the same book twice
      Verifies member existence
      Verifies book existence
      Confirms deletion before removing a book
      
🎯 Future Improvements

      Admin login system
      Fine calculation for overdue books
      Due dates and return deadlines
      Book reservation system
      Binary file storage
      Database integration (MySQL/SQLite)
      Report generation
      GUI version using Qt
    
