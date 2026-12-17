#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addArticle();              // Adds a new article to the model
    void removeArticle();           // Removes selected article
    void filterTable();             // Applies filter based on input
    void clearFilter();             // Clears active filter
    void handleItemChange(QStandardItem *item); // Handles edits in table

private:
    void setupUI();                 // Builds and arranges UI components
    void setupModel();              // Initializes data model and proxy
    void applyRowColors();          // Applies conditional row colouring
    bool validateInput();          // Validates user input before adding

    bool isValidWord(const QString &word); // Checks if input text is valid

    QTableView *tableView;          // Displays article data

    // Input fields
    QLineEdit *authorEdit;
    QLineEdit *titleEdit;
    QLineEdit *journalEdit;
    QLineEdit *pagesEdit;
    QLineEdit *filterEdit;

    // Numeric inputs
    QSpinBox *yearSpin;
    QSpinBox *volumeSpin;
    QSpinBox *issueSpin;

    QComboBox *filterCombo;         // Filter category selector

    // Action buttons
    QPushButton *addBtn;
    QPushButton *removeBtn;
    QPushButton *filterBtn;
    QPushButton *clearBtn;

    QStandardItemModel *model;      // Data storage model
    QSortFilterProxyModel *proxy;   // Filtering/sorting proxy layer
};

#endif