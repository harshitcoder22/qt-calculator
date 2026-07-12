#include "CalculatorWindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLineEdit>
#include <QFont>
#include <QSizePolicy>
#include <QMessageBox>
#include <cmath>

CalculatorWindow::CalculatorWindow(QWidget *parent)
    : QMainWindow(parent)
    , currentInput("0")
    , previousInput("")
    , currentOperator("")
    , isNewInput(true)
    , hasDecimal(false)
{
    setWindowTitle("Calculator");
    setFixedSize(400, 600);
    createUI();
}

CalculatorWindow::~CalculatorWindow() {}

void CalculatorWindow::createUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(5);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // Display
    display = new QLineEdit(this);
    display->setReadOnly(true);
    display->setText("0");
    display->setAlignment(Qt::AlignRight);
    display->setFont(QFont("Segoe UI", 24, QFont::Normal));
    display->setStyleSheet(
        "QLineEdit {"
        "   background-color: #1e1e1e;"
        "   color: #ffffff;"
        "   border: 2px solid #3c3c3c;"
        "   border-radius: 5px;"
        "   padding: 10px;"
        "   min-height: 70px;"
        "   max-height: 70px;"
        "}"
    );
    display->setMinimumHeight(70);
    display->setMaximumHeight(70);
    mainLayout->addWidget(display);

    // Button grid
    QGridLayout *gridLayout = new QGridLayout();
    gridLayout->setSpacing(5);

    // Button labels and positions
    struct ButtonInfo {
        QString label;
        int row;
        int col;
        int rowSpan;
        int colSpan;
        const char *slot;
    };

    QList<ButtonInfo> buttons = {
        {"CE", 0, 0, 1, 1, SLOT(clearPressed())},
        {"C", 0, 1, 1, 1, SLOT(clearPressed())},
        {"⌫", 0, 2, 1, 1, SLOT(backspacePressed())},
        {"÷", 0, 3, 1, 1, SLOT(operatorPressed())},
        
        {"7", 1, 0, 1, 1, SLOT(digitPressed())},
        {"8", 1, 1, 1, 1, SLOT(digitPressed())},
        {"9", 1, 2, 1, 1, SLOT(digitPressed())},
        {"×", 1, 3, 1, 1, SLOT(operatorPressed())},
        
        {"4", 2, 0, 1, 1, SLOT(digitPressed())},
        {"5", 2, 1, 1, 1, SLOT(digitPressed())},
        {"6", 2, 2, 1, 1, SLOT(digitPressed())},
        {"−", 2, 3, 1, 1, SLOT(operatorPressed())},
        
        {"1", 3, 0, 1, 1, SLOT(digitPressed())},
        {"2", 3, 1, 1, 1, SLOT(digitPressed())},
        {"3", 3, 2, 1, 1, SLOT(digitPressed())},
        {"+", 3, 3, 1, 1, SLOT(operatorPressed())},
        
        {"±", 4, 0, 1, 1, SLOT(signPressed())},
        {"0", 4, 1, 1, 1, SLOT(digitPressed())},
        {".", 4, 2, 1, 1, SLOT(decimalPressed())},
        {"=", 4, 3, 1, 1, SLOT(equalsPressed())},
        
        {"%", 5, 0, 1, 1, SLOT(percentPressed())}
    };

    for (const auto& btn : buttons) {
        QPushButton *button = new QPushButton(btn.label, this);
        button->setFixedSize(80, 60);
        
        // Style based on button type
        QString style;
        if (btn.label == "=" || btn.label == "+" || btn.label == "−" || 
            btn.label == "×" || btn.label == "÷") {
            style = 
                "QPushButton {"
                "   background-color: #f5923e;"
                "   color: white;"
                "   border: none;"
                "   border-radius: 5px;"
                "   font-size: 18px;"
                "   font-weight: bold;"
                "}"
                "QPushButton:hover { background-color: #f7a75e; }"
                "QPushButton:pressed { background-color: #d4782e; }";
        } else if (btn.label == "CE" || btn.label == "C" || btn.label == "⌫" || btn.label == "±" || btn.label == "%") {
            style = 
                "QPushButton {"
                "   background-color: #767676;"
                "   color: white;"
                "   border: none;"
                "   border-radius: 5px;"
                "   font-size: 16px;"
                "}"
                "QPushButton:hover { background-color: #8a8a8a; }"
                "QPushButton:pressed { background-color: #5c5c5c; }";
        } else {
            style = 
                "QPushButton {"
                "   background-color: #3c3c3c;"
                "   color: white;"
                "   border: none;"
                "   border-radius: 5px;"
                "   font-size: 18px;"
                "}"
                "QPushButton:hover { background-color: #4c4c4c; }"
                "QPushButton:pressed { background-color: #2c2c2c; }";
        }
        
        button->setStyleSheet(style);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        
        // Connect the button
        connect(button, SIGNAL(clicked()), this, btn.slot);
        
        gridLayout->addWidget(button, btn.row, btn.col, btn.rowSpan, btn.colSpan);
    }

    mainLayout->addLayout(gridLayout);
    mainLayout->setStretch(0, 1);
    mainLayout->setStretch(1, 4);
}

void CalculatorWindow::digitPressed()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    QString digit = button->text();
    
    if (isNewInput) {
        currentInput = digit;
        isNewInput = false;
        hasDecimal = false;
    } else {
        if (currentInput == "0" && digit != ".") {
            currentInput = digit;
        } else {
            currentInput += digit;
        }
    }
    updateDisplay();
}

void CalculatorWindow::operatorPressed()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    QString op = button->text();
    
    if (!previousInput.isEmpty() && !isNewInput) {
        equalsPressed();
    }
    
    previousInput = currentInput;
    currentOperator = op;
    isNewInput = true;
    hasDecimal = false;
}

void CalculatorWindow::equalsPressed()
{
    if (previousInput.isEmpty() || currentOperator.isEmpty()) {
        return;
    }
    
    double first = previousInput.toDouble();
    double second = currentInput.toDouble();
    double result = calculate(first, second, currentOperator);
    
    currentInput = QString::number(result, 'g', 15);
    previousInput.clear();
    currentOperator.clear();
    isNewInput = true;
    hasDecimal = currentInput.contains('.');
    updateDisplay();
}

double CalculatorWindow::calculate(double first, double second, const QString& op)
{
    if (op == "+") return first + second;
    if (op == "−") return first - second;
    if (op == "×") return first * second;
    if (op == "÷") {
        if (second == 0) {
            QMessageBox::warning(this, "Error", "Cannot divide by zero!");
            return 0;
        }
        return first / second;
    }
    return 0;
}

void CalculatorWindow::clearPressed()
{
    currentInput = "0";
    previousInput.clear();
    currentOperator.clear();
    isNewInput = true;
    hasDecimal = false;
    updateDisplay();
}

void CalculatorWindow::decimalPressed()
{
    if (isNewInput) {
        currentInput = "0.";
        isNewInput = false;
        hasDecimal = true;
    } else if (!hasDecimal) {
        currentInput += ".";
        hasDecimal = true;
    }
    updateDisplay();
}

void CalculatorWindow::backspacePressed()
{
    if (isNewInput) {
        return;
    }
    
    if (currentInput.length() > 1) {
        if (currentInput.endsWith('.')) {
            hasDecimal = false;
        }
        currentInput.chop(1);
    } else {
        currentInput = "0";
        isNewInput = true;
        hasDecimal = false;
    }
    updateDisplay();
}

void CalculatorWindow::signPressed()
{
    if (currentInput == "0") return;
    
    if (currentInput.startsWith('-')) {
        currentInput.remove(0, 1);
    } else {
        currentInput.prepend('-');
    }
    updateDisplay();
}

void CalculatorWindow::percentPressed()
{
    double value = currentInput.toDouble() / 100.0;
    currentInput = QString::number(value, 'g', 15);
    if (currentInput.contains('.')) {
        hasDecimal = true;
    }
    updateDisplay();
}

void CalculatorWindow::updateDisplay()
{
    display->setText(currentInput);
}
