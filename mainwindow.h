//line checks whether mainwindow_h is already defined, if not defined,code below it can be included,...
//.it helps prevents the same header file from being included multiple times.
#ifndef MAINWINDOW_H
//Once it is defined, the compiler knows that this header file has already started being included.
//It works together with #ifndef.
#define MAINWINDOW_H

// QMW class, class provides the basic structure for main application window
//created calci window - provides features such as mainwindow AREA and support for dock pannels
#include <QMainWindow>

//allow us to create a pannel inside or beside the mainwindow,
//in calci- displaying calci history- that pannel can be open or close by user
#include <QDockWidget>

//used to dipslay items in a list.
//in calci , previous calculations are displayed as seperate list items,
#include <QListWidget>

//provides info about keyboard keys pressed by user, ....Our calculator uses this class to support keyboard operations
#include <QKeyEvent>


// preprocessor macros. a namespace groups releated names together to avoid naming conflicts.,,,ORGANIZE Its class and featurre
QT_BEGIN_NAMESPACE
//. It is used for classes generated from Qt Designer UI files. Our calculator's visual design is stored in mainwindow.ui.
//The Ui namespace helps us access the generated interface class.
//Declares the UI class for the main window.
namespace Ui
{
class MainWindow;
}

//This line marks the end of the Qt namespace section started by QT_BEGIN_NAMESPACE
//Everything written after this line belongs to the Qt namespace
QT_END_NAMESPACE


//declare our mainwindow class (class name) , and : public Qmw - our class inherits features from qt mainwindow class. ...(allow to use features of main application window
//We add our own calculator functions and variables to this class.
class MainWindow : public QMainWindow
{
  //special Qt macro used to enable features- include signal and slots, obj features, help object communicate with each other,.
//Our calculator uses Qt's event and slot mechanisms to respond to button clicks.
    Q_OBJECT


public:

    //declares the constructor of the MainWindow class, runs when obj created.
   // The keyword explicit prevents certain unwanted automatic conversions.
    ////Declares the constructor that creates the calculator window.
    explicit MainWindow(QWidget *parent = nullptr);
   // This line declares the destructor of the MainWindow class. A destructor runs when an object is destroyed
    ~MainWindow();

    ///A slot is a function that can respond to signals, such as a button being clicked.
    //Private slots are intended for use within the class and its permitted access contexts.
private slots:  //Our calculator uses a slot to handle calculator button clicks

    //declare fun name - onButtonclicked(), no return tyoe,
    //In our calculator, this function identifies which button was pressed and performs the corresponding action
    void onButtonClicked();

private:

  // is used to access the widgets that we designed in the mainwindow.ui file
    //ui::mw -generated user interface class - *ui pointer refer to interface obj, through this pointer we can access buttons and display boxes
    Ui::MainWindow *ui;

    // Existing calculator variables
    double firstNumber = 0; //store the first number entered for a calculation.10, 5.5, or 25.75
    QString pendingOperator; // var name pendingoperator, store mathmetical operator selected by user, qstring- qt datatype used to store text. 10 +
                   // When you enter 10 + 5, the calculator stores + in pendingOperator so it knows which operation to perform after you enter the second number.
     //Checks whether to start a new number or continue the current number.
    bool waitingForNewNumber = true; //If waitingForNewNumber is true, the calculator replaces the display with the new digit and sets it to false.
                                     //Otherwise, it adds the new digit to the existing number.

    // History panel
    QDockWidget *historyDock; //A dock widget is a panel that can appear beside the main application window. In our calculator,(Points to the panel) this panel opens when we click the History button. It contains the area where previous calculations are displayed.
    QListWidget *historyList;//A list widget displays items one below another. In our calculator, each previous calculation is added as a separate item in this list. For example, 5 + 3 = 8 can appear in the history panel.

    // Existing calculator function
    void calculateResult(); // This line declares a function named calculateResult().
    //This function performs the selected mathematical operation, such as addition, subtraction, multiplication, or division. Its actual working code is written in mainwindow.cpp


    // Keyboard support //// Handles keyboard keys pressed by the user
    void keyPressEvent(QKeyEvent *event) override; //which handles keyboard key presses. QKeyEvent *event provides information about which key the user pressed. The keyword override means this function replaces an existing virtual function from the parent class, QMainWindow. In our calculator, it helps us use keyboard keys such as numbers, +, −, Enter, Backspace, and Escape.
};

#endif // MAINWINDOW_H

//All the variables and function declarations for this class appear above it.

