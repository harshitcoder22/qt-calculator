#ifndef CALCULATORWINDOW_H
#define CALCULATORWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QMap>
#include <QString>

class CalculatorWindow : public QMainWindow
{
    Q_OBJECT

public:
    CalculatorWindow(QWidget *parent = nullptr);
    ~CalculatorWindow();

private slots:
    void digitPressed();
    void operatorPressed();
    void equalsPressed();
    void clearPressed();
    void decimalPressed();
    void backspacePressed();
    void signPressed();
    void percentPressed();

private:
    QLineEdit *display;
    QString currentInput;
    QString previousInput;
    QString currentOperator;
    bool isNewInput;
    bool hasDecimal;
    
    void updateDisplay();
    double calculate(double first, double second, const QString& op);
    void createUI();
};

#endif // CALCULATORWINDOW_H
