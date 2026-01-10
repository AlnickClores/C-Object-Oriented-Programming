#include <iostream>

class Book {
  private:
  bool isCheckedOut;
  
  protected:
  std::string title;
  std::string author;
  
  public:
  Book(std::string title, std::string author) {
      this->title = title;
      this->author = author;
      this->isCheckedOut = false;
  }     
  
  bool checkOut() {
      if(isCheckedOut) {
        return false;  
      }
      isCheckedOut = true;
      return true;
  }
  
  bool returnBook() {
      if(!isCheckedOut) {
        return false;  
      }
      isCheckedOut = false;
      return true;
  }

  
  std::string getBook() {
      return title;
  }
  
  void printInfo() {
      std::cout << "Book Info:" << "\n";
      std::cout << "Title: " << title << "\n";
      std::cout << "Author: " << author << "\n";
      std::cout << "Status: " << ((isCheckedOut) ? "Checked Out" : "Available") << "\n";
  }
};

class LibraryUser {
  protected:
  int userId;
  std::string name;
  
  public:
  LibraryUser(int userId, std::string name) {
      this->userId = userId;
      this->name = name;
  }
  
  void printInfo() {
      std::cout << "\nUser ID: " << userId << "\n";
      std::cout << "Name: " << name;
  }
};

class StudentUser: public LibraryUser {
  private:
  std::string course;
  
  public:
  StudentUser(int userId, std::string name, std::string course): LibraryUser(userId, name) {
      this->course = course;
  }
  
  void borrowBook(Book& book) {
      printInfo();
      std::cout << " " << "(" << course << ")" << "\n";
      
      if(book.checkOut()) {
        std::cout << name << " borrowed the book: " << book.getBook() << "\n\n";
      } else {
          std::cout << name << " tried to borrow the book, but it is checked out." << "\n\n";
      }
      
      book.printInfo();
  }
  
  void returnBook(Book& book) {
      printInfo();
      std::cout << " " << "(" << course << ")" << "\n";
      
      if(book.returnBook()) {
        std::cout << name << " returned the book: " << book.getBook() << "\n\n";
      } else {
        std::cout << name << " tried to return the book, but it is not checked out." << "\n\n";
      }

      book.printInfo();
  }
};

class TeacherUser: public LibraryUser {
  private:
  std::string department;
  
  public:
  TeacherUser(int userId, std::string name, std::string department): LibraryUser(userId, name) {
      this->department = department;
  }
  
    void borrowBook(Book& book) {
      printInfo();
      std::cout << " " << "(" << department << ")" << "\n";
      
      if(book.checkOut()) {
        std::cout << name << " borrowed the book: " << book.getBook() << "\n\n";
      } else {
          std::cout << name << " tried to borrow the book, but it is checked out." << "\n\n";
      }
      
      book.printInfo();
  }
  
  void returnBook(Book& book) {
      printInfo();
      std::cout << " " << "(" << department << ")" << "\n";
      
      if(book.returnBook()) {
        std::cout << name << " returned the book: " << book.getBook() << "\n\n";
      } else {
        std::cout << name << " tried to return the book, but it is not checked out." << "\n\n";
      }

      book.printInfo();
  }
};

int main() {
    Book book1("Clean Code", "Robert C. Martin");
    StudentUser student(19112112, "Alice Guo", "Computer Science");
    TeacherUser teacher(024412, "Londren Velasco", "IT");
    
    book1.printInfo();
    student.borrowBook(book1);
    teacher.borrowBook(book1);
    student.returnBook(book1);
    teacher.borrowBook(book1);

    return 0;
}
