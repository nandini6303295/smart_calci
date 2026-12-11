
#include "mainwindow.h"  // including own header files , contains declaration and fun , variables
#include "ui_mainwindow.h"// It provides access to the widgets designed in Qt Designer, such as calculator buttons and display boxes.

#include <QKeyEvent> //This line includes the Qt class used to handle keyboard events.
#include <QPushButton> // clickable button.//uses buttons for numbers, mathematical operators, clearing the display, and calculating results// respond when a button is clicked.
#include <QLineEdit> // calculator uses line edits to display the expression and calculation result.//read the displayed text using functions such as setText() and text().
#include <QFont> // Includes the class used to control font settings.
#include <QDockWidget> // Includes the class used to create the history panel.
#include <QListWidget>//// Includes the class used to display calculation history.
#include <QAction>//Actions are often used with menus, toolbars, and keyboard shortcuts.
#include <QtMath>// Includes Qt mathematical functions, such as square root.
#include <QStringList>//// Includes the class used to store a list of strings.
#include <cmath> //// Includes standard C++ mathematical functions.

// Constructor//A constructor is a special function that runs automatically when an object is created.
// Initializes the calculator window

MainWindow::MainWindow(QWidget *parent) //Initializes the calculator window
    : QMainWindow(parent),//The colon : begins the member initializer list. It initializes the parent class before the constructor body executes.
      ui(new Ui::MainWindow) //This line creates the UI object that connects your C++ code to the widgets you designed in mainwindow.ui.
{
    ui->setupUi(this); //ui accesses ur ui obj , setupui- creates and arranges( cal ui) the widgets defined in mainwndw.ui, this - refer to current mw obj.

    // Window settings
    setWindowTitle("Smart Calculator"); //Sets the calculator window title
    setMinimumSize(350, 560); //Sets the minimum window size
    resize(380, 650);//your calculator starts at 380 × 650 pixels but can be resized within the allowed limits

    // Create the right-side history panel
    historyDock = new QDockWidget("Calculation History", this);// Creates the calculation history panel
    historyDock->setAllowedAreas(Qt::RightDockWidgetArea); //Allows the history panel on the right side only
    historyDock->setFeatures(QDockWidget::DockWidgetClosable); //// Allows the history panel to be closed

    // Create the history list
    historyList = new QListWidget(historyDock);//Creates a list widget inside the history panel.
    historyDock->setWidget(historyList); ///Places the history list inside the dock panel.
   // Line 36 creates the list.
   // Line 37 puts that list into the history panel.

    // Add panel to the right side
    addDockWidget(Qt::RightDockWidgetArea, historyDock); //Adds/attach the history panel to the right side of the main window.

    // Hide history when application starts
    historyDock->hide(); //when the History button is clicked, the panel can be shown again.


    // Connect History button ///When the History button is clicked, detect that click.
    connect(ui->historyButton, &QPushButton::clicked,historyDock, &QDockWidget::show);
    // connect() — connects an event to a function that should respond to it.
    // ui->historyButton — accesses the History button you designed in Qt Designer.
    // &QPushButton::clicked — identifies the signal emitted when the button is clicked
//________________________________________________________________________________________________-
    // NOVA theme
    setStyleSheet(
        "QMainWindow, QWidget {"
        "background-color: #171827;"
        "color: white;"
        "}"
        "QLineEdit {"
        "background-color: #202136;"
        "color: white;"
        "border: none;"
        "padding: 12px;"
        "}"
        "QPushButton {"
        "background-color: #292A40;"
        "color: white;"
        "border: none;"
        "border-radius: 18px;"
        "padding: 8px;"
        "font-size: 17px;"
        "}"
        "QPushButton:pressed {"
        "background-color: #555577;"
        "}"
    );

    // Style expression and result displays
    ui->expressionDisplay->setReadOnly(true);
    ui->resultDisplay->setReadOnly(true);

    ui->expressionDisplay->setAlignment(Qt::AlignRight);
    ui->resultDisplay->setAlignment(Qt::AlignRight);

    ui->expressionDisplay->setText("");
    ui->resultDisplay->setText("0");

    ui->expressionDisplay->setStyleSheet(
        "font-size: 16px;"
        "color: #B6A0FF;"
    );

    ui->resultDisplay->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: white;"
    );

    // Style the History button
    ui->historyButton->setStyleSheet(
        "background-color: #30264F;"
        "color: #C7B4FF;"
        "border: 1px solid #8058E8;"
        "border-radius: 12px;"
        "padding: 8px 12px;"
        "font-size: 14px;"
    );

    // Style the history list
    historyList->setStyleSheet(
        "QListWidget {"
        "background-color: #202136;"
        "color: white;"
        "border: none;"
        "padding: 8px;"
        "font-size: 15px;"
        "}"
        "QListWidget::item {"
        "padding: 12px;"
        "border-bottom: 1px solid #383850;"
        "}"
        "QListWidget::item:selected {"
        "background-color: #514078;"
        "}"
    );

    // Style the history panel title
    historyDock->setStyleSheet(
        "QDockWidget {"
        "background-color: #171827;"
        "color: white;"
        "}"
        "QDockWidget::title {"
        "background-color: #292A40;"
        "color: #B6A0FF;"
        "padding: 10px;"
        "}"
    );

    // Purple operator buttons
    QStringList operatorNames = {
        "divideButton",
        "multiplyButton",
        "subtractButton",
        "addButton"
    };

    for (const QString &name : operatorNames) {
        QPushButton *button = findChild<QPushButton *>(name);

        if (button) {
            button->setStyleSheet(
                "background-color: #8058E8;"
                "color: white;"
                "border: none;"
                "border-radius: 18px;"
                "font-size: 20px;"
            );
        }
    }

    // Highlight equals button
    QPushButton *equals =
        findChild<QPushButton *>("equalsButton");

    if (equals) {
        equals->setStyleSheet(
            "background-color: #B6A0FF;"
            "color: #171827;"
            "border: none;"
            "border-radius: 18px;"
            "font-size: 20px;"
            "font-weight: bold;"
        );
    }
//____________________________________________________________________________________
    // Connect calculator buttons to one handler/function
    // History button has its own connection above.///in constructor
    //Find all child objects that are buttons, and return them as a list of button pointers
    const auto buttons = findChildren<QPushButton *>(); //// Finds all buttons in the window

    for (QPushButton *button : buttons) //qpb says object is a button, * button is pointer.button is var, refers to the current button bring processed
        //for example, during one iteration, button might point to button1. During the next iteration, it might point to button2.
    {
        if (button->objectName() == "historyButton") //Checks whether the current button is History /////if the current button's object name is button1, this function returns "button1".
                                                      //If the current button is the History button, it returns "historyButton".
            continue;

//If the current button is historyButton, continue skips the general connection code below.
// If it is any other button, the program proceeds to the connect() statement.
//Important: continue does not stop the entire loop. It skips only the current iteration.

        connect(button, &QPushButton::clicked,this, &MainWindow::onButtonClicked); //When this button is clicked, call the onButtonClicked() function.

    //connect() connects a button's clicked signal to the onButtonClicked() function, so the function executes whenever that button is clicked.

    }

//--------------------------------------------------------------
    // Allow keyboard input when the window is active
    setFocusPolicy(Qt::StrongFocus); //setFocusPolicy()-widget can receive keyboard focus.,,,qt::strongFOCUS-,allows the window to receive focus through mouse clicks and keyboard navigation, such as the Tab key.

    ui->expressionDisplay->setFocusPolicy(Qt::NoFocus); //Prevents the expression display from taking focus //want it to display information, not receive keyboard input directly.
    ui->resultDisplay->setFocusPolicy(Qt::NoFocus); //***Prevents the result display from taking focus //show 13, but the user should not need to click inside that display before using the calculator's keyboard handling.

    for (QPushButton *button : buttons) //Processes every calculator button
    {
        button->setFocusPolicy(Qt::NoFocus);
        //setFocusPolicy() changes the button's focus behavior.
        //Qt::NoFocus prevents the button from receiving keyboard focus.
    }
}

// Destructor
MainWindow::~MainWindow()   // mw class name , ~ des , mw() destructor belong to mw class
{
    delete ui;
    //Destroys that UI object and releases its allocated memory.
}


//------------------------------------------------------------------------------

// Handle calculator button clicks
void MainWindow::onButtonClicked() //mw calci window class name , bc() function....connection tells Qt to call onButtonClicked() when the connected button is clicked.
{
    QPushButton *button = qobject_cast<QPushButton *>(sender()); // Declares a pointer for the clicked button //
//If you clicked button 1, sender() identifies button 1.
//If you clicked button 2, sender() identifies button 2
    ///if you click 2, the variable button points to the 2 button.//Identifies the button that was clicked
    if (!button)  //button contains the pointer obtained from qobject_cast.....//Checks whether a valid button was found
        return;

    //KEY stores num,operators
    QString key = button->text(); // button points to clicked button-.....text() returns the text displayed on the button.
    //= stores that text in key.....2 is text() not integer ...
    QString current = ui->resultDisplay->text(); // if the display currently shows 12, then:..stores "12" in the variable current

    // Clear -> 12 +
    if (key == "AC")
    {
        firstNumber = 0; // first it was 12 , after AC - resett 12 to 0
        pendingOperator.clear(); // Remove the stored + operator stored in memory.
        ui->expressionDisplay->clear(); //Clear the expression 12 +
        ui->resultDisplay->setText("0");//Show 0 on the display
        waitingForNewNumber = true;// prepare for a fresh calculation
        return;// exit
    }
//-------------------------
    // Backspace
    if (key == "⌫" || key == "Backspace")
    {
        if (!waitingForNewNumber) //"If we are NOT waiting to start a new number, execute the code inside." ..123 .
        {
            //If I am not waiting for a new number, remove the last digit from the current number."
            current.chop(1);

            if (current.isEmpty() || current == "-") // if current num 8 , chop(1) then empty..// if -4 NUM , chop only 4 , we have - only
                current = "0";    ///so if any of the condition is true , replace current = 0;

            ui->resultDisplay->setText(current);
        }
        return;
// If you click another button, such as + or 5, the Backspace condition is false, so the program skips this entire block and continues to the next logic.
   //Example: You enter 12 and click +. The calculator now waits for the second number.
        //false   Entering 12                 true Clicked +
   //After clicking 3, it becomes false again because you have started entering the next number.
    }
//__________________________

    // Digits
    if (key.size() == 1 && key >= "0" && key <= "9") //This line checks whether you clicked a single digit from 0 to 9
    {
        if (waitingForNewNumber || current == "0") //This condition decides whether to start a new number or continue the existing number.
        {
            ui->resultDisplay->setText(key);   //This displays the value stored in key on the screen.
            waitingForNewNumber = false;
        } else
        {
            ui->resultDisplay->setText(current + key); //current is "5".// key is "2". //current + key joins the two text values. 52
        }
        return;
    }
    //____________________________________________________________---

    // Decimal point
    if (key == ".") //Check whether the decimal point was clicked

    {
        if (waitingForNewNumber) //Check whether a fresh number is needed
        {
            ui->resultDisplay->setText("0.");//Start the new number as 0.
            waitingForNewNumber = false; //Tell the calculator that number entry has started
        }
         else if (!current.contains(".")) // Add a dot only if current has no dot already
        {
            ui->resultDisplay->setText(current + "."); // Add the decimal point to the end
        }
        return;
    }

    double value = ui->resultDisplay->text().toDouble();

 //----------------------------------------------------

    // Percentage

    if (key == "%") // Check whether the % button was clicked
    {
        ui->resultDisplay->setText( // Update the number shown on the display
                    QString::number(value / 100.0, 'g', 12)); //12 sets the precision to up to 12 significant digits.
        waitingForNewNumber = true;
        //For example, you enter 50, click %, and get 0.5. If you then click 2, this flag tells the digit code to start a fresh number rather than append 2 to 0.5.
        return;
    }
//----------------------------------------------
    // Change sign //The ± button changes a positive number to a negative number, or a negative number to a positive number.
    if (key == "±" || key == "+/-")
    {
        if (value != 0) ////Change the sign only if the number is not zero
        {

            ui->resultDisplay->setText(
                QString::number(-value, 'g', 12) //'g' tells Qt to use a general number format
            );
        }
        return;
    }
//_______________________________________________
    // Square root

    if (button->objectName() == "sqrtButton") // Check whether the clicked button is the square root button
    {
        if (value >= 0) //// Check whether the number is zero or positive.
        {
            QString original = ui->resultDisplay->text(); //Save the number currently displayed as text

            double result = qSqrt(value); //qSqrt() is a Qt math function that calculates a square root.


            QString resultText = QString::number(result, 'g', 12); //Convert the numeric answer into text.result = 5;
           // resultText = "5";

            ui->expressionDisplay->setText("√(" + original + ")"); //This line updates the expression display at the top of your calculator.
             //√(25) , gives this in exp disp

            ui->resultDisplay->setText(resultText);

            // Add square root calculation to History
            QString historyEntry = "√(" + original + ") = " + resultText; //√( + 25 + ) =  + 5 .....//stored - √(25) = 5

            historyList->insertItem(0, historyEntry); //historyList is the list widget inside your History panel .//0 means the first position, at the top of the list.

            waitingForNewNumber = true;
        }
        else
        {
            ui->expressionDisplay->setText(
                "Square root error"
            );
            ui->resultDisplay->setText("Error");
            waitingForNewNumber = true;
        }

        return;
    }
//________________________________________________________________________________________


    // Select operator //// Check whether the clicked button is an arithmetic operator.
    if (key == "+" || key == "-" || key == "−" ||
        key == "*" || key == "×" ||
        key == "/" || key == "÷")
    {
       // Save the current number as the first number.
        firstNumber = value;

        if (key == "×") key = "*"; // Convert the display multiplication symbol to the C++ operator.
        if (key == "÷") key = "/";
        if (key == "−") key = "-"; // Convert the other minus symbol to the standard minus character.


        pendingOperator = key;     // Remember which operation the user selected.


        QString shownOperator = key;    // Make a separate text variable for the operator shown on screen.


        if (key == "*") shownOperator = "×";   // Display × instead of *.
        if (key == "/") shownOperator = "÷";    // Display ÷ instead of /.
        if (key == "-") shownOperator = "−";    // Display − instead of -.

        // Show the first number and operator in the expression display.

        ui->expressionDisplay->setText(QString::number(firstNumber, 'g', 12) + " " + shownOperator); // Add a space and operator.

        waitingForNewNumber = true;     // The next digit should start a new number.

        return;
    }

//_________________________________________________________________

    // Equals ///// Check whether the user clicked the Equals button.

    if (key == "=")
    {
        if (pendingOperator.isEmpty() || waitingForNewNumber)  // If no operator was selected OR no second number was entered,
                                                                 // stop without performing a calculation.
            return;

        ui->expressionDisplay->setText( ui->expressionDisplay->text() + " " + ui->resultDisplay->text() );
//This reads whatever is already displayed in the expression display. 12 +
        //This joins the existing expression with the number currently shown in the result display. 12 + ........result display 3 .........exp built as - 12 + 3
        //dds a space between the operator and the second number....adds a space between the operator and the second number.
     // Update the expression display........setText() replaces the expression display's current text with the newly joined text.

        calculateResult();
       // I have saved the first number, saved the operator, and entered the second number. Now calculate the answer."
       //Inside calculateResult(), your code should use the saved first number, the pending operator, and the current second number to determine the answer.
      //  For example, for 12 + 3:

    }

//The Select Operator section stores the first number and operator. The Equals section checks whether the calculation is ready, builds the expression, and calls calculateResult() to obtain the answer.

}


//____________________________________________________



// Calculate and save history
// This function performs the selected arithmetic calculation.

void MainWindow::calculateResult()
{
    // Read the second number from the result display.
     double secondNumber = ui->resultDisplay->text().toDouble();

     // Create a variable to store the final answer.
         double result = 0;

    if (pendingOperator == "+")
    {
        result = firstNumber + secondNumber;
    }
    else if (pendingOperator == "-")
    {
        result = firstNumber - secondNumber;
    }
    else if (pendingOperator == "*")
    {
        result = firstNumber * secondNumber;
    }
    else if (pendingOperator == "/")
    {
        if (secondNumber == 0)
        {
            ui->resultDisplay->setText("Cannot divide by zero");
            pendingOperator.clear();
            waitingForNewNumber = true;
            return;
        }

        result = firstNumber / secondNumber;
    }
    else //If none of the supported operators matches
    {
        return;// Stop because there is no valid operation to perform.
    }

    if (!std::isfinite(result))
    // Check whether the answer is a valid finite number.
    {
         // If it is not finite (for example, infinity or NaN), show an error.
        ui->resultDisplay->setText("Error");
    }
    else
    {
        // // Convert the numeric answer into text and display it.
        ui->resultDisplay->setText(QString::number(result, 'g', 12)
        );

        //Your code stores this answer in result before displaying it.
    }

//________________________________________________________________________________

    // Record the completed calculation
    // Save the calculation and its answer in History.
    QString historyEntry = ui->expressionDisplay->text() + " = " + ui->resultDisplay->text();
//Read the expression displayed on the screen,12 + 3               //Read the answer displayed on the screen, 15

   // Add the history entry at the top of the History list.
    historyList->insertItem(0, historyEntry);

 // Save the answer as the first number for a possible next calculation.
    // Example: firstNumber becomes 15.
    firstNumber = result;
    pendingOperator.clear(); // Clear the saved operator because this calculation is complete.
    waitingForNewNumber = true; // Make the next digit start a fresh number.

}
// End of the calculateResult() function.

//_______________________________________________________________________________________

// Keyboard support
//when you press 5 on your keyboard, the calculator should behave as if you clicked the 5 button on the screen.
void MainWindow::keyPressEvent(QKeyEvent *event) //QKeyEvent is a Qt type that represents a keyboard event.
//if you press the keyboard number 5, the event contains information about that key.
{
    int key = event->key(); //ind out which keyboard key was pressed and store its key code in the variable key

    // Number keys
    if (key >= Qt::Key_0 && key <= Qt::Key_9)  //Both conditions must be true. //Qt::Key_0 and Qt::Key_9 are Qt's predefined key codes for the number keys.
    {
        QString buttonName = "button" + QString::number(key - Qt::Key_0); //QString::number(5) //"5".Join the tex button5

        QPushButton *button = findChild<QPushButton *>(buttonName); //Qt searches your calculator window for a push button with the object name button5.
//If it finds the button, button points to that button. If it doesn't find one, button will be nullptr (no valid button found).

        if (button)//This checks whether button points to a valid button.
            button->click();

        //you don't need to write separate number-entry logic here. The keyboard code reuses the logic you already wrote for your calculator buttons.

        return;

//        For example, when you press 5 on the keyboard:
//        The code identifies the 5 key.
//        It creates the name "button5".
//        Qt finds the matching button.
//        button->click() clicks it through code.
//        Your calculator's existing button-click handler processes the 5, just as it would after a mouse click.
         }

 //______________________________________________________________
    // Decimal point
    if (key == Qt::Key_Period || key == Qt::Key_Comma)  // Check if . or , is pressed
    {
        ui->decimalButton->click(); //Click the decimal button
    }
    // Operators
    else if (key == Qt::Key_Plus) // pressed +
    {
        ui->addButton->click(); // click addition button
    }
    else if (key == Qt::Key_Minus) //-
    {
        ui->subtractButton->click();
    }
    else if (key == Qt::Key_Asterisk) //*
    {
        ui->multiplyButton->click();
    }
    else if (key == Qt::Key_Slash)  // --/
    {
        ui->divideButton->click();
    }
    // Equals
    else if (key == Qt::Key_Return ||  // return presssed
             key == Qt::Key_Enter ||   //enter
             key == Qt::Key_Equal)      // =
    {
        ui->equalsButton->click();
    }
    // Backspace
    else if (key == Qt::Key_Backspace)
    {
        ui->backspaceButton->click();
    }
    // Clear
    else if (key == Qt::Key_Escape)
    {
        ui->clearButton->click();
    }
    else
    {
        QMainWindow::keyPressEvent(event); // If none of the above keys match
                                          // Pass the event to Qt's base class
    }
}


//______________________________________________________________________________________________________

//secondNumber gets the second number from the result display and converts it from text to a number.

//result stores the answer calculated by the selected operation.

//if and else if select which arithmetic operation to perform.

//The nested if (secondNumber == 0) prevents division by zero.

//QString::number() converts the answer to text, and setText() displays it.
