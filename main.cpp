#include "mainwindow.h" //That file declares the MainWindow class, which represents your calculator window.
//We need to include it so that main.cpp knows what MainWindow is. Without this header, the compiler may not recognize the class when we create its object.
#include <QApplication>
//It manages the main application and helps handle events such as mouse clicks, keyboard input, and window actions. Since your calculator is a graphical application, it needs a QApplication object to run properly. This class helps manage the application's event system.

int main(int argc, char *argv[])
// This is the main() function, where execution of your C++ program begins. The keyword int means the function returns an integer when the program finishes. argc stores the number of command-line arguments, and argv contains those arguments as text. These arguments allow the application to receive information when it starts.
{
    QApplication a(argc, argv); //It initializes the Qt application and passes the command-line arguments to it. The application object manages events, such as button clicks and keyboard presses, while the calculator is running. We need this object before displaying the calculator window.
    MainWindow w; //This line creates an object named w of the MainWindow class. The MainWindow class contains the design and behavior of your calculator window. Creating this object initializes the window using the constructor defined in mainwindow.cpp. At this point, the window object exists, but it has not yet been told to appear on the screen.
    w.show();//This line tells the calculator window object w to appear on the screen. The show() function makes the window visible to the user. Without this line, the window object could exist without being displayed. After this line, the user can see and interact with the calculator.
    return a.exec(); //The event loop waits for and processes events, such as clicking calculator buttons, typing numbers, and closing the window. When the application finishes, exec() returns an exit code, which is returned by main()
}
//main.cpp starts the Qt application, creates and displays the calculator window, and keeps it running so the user can interact with it.
