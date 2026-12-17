#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QDate>
#include <QMessageBox>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    setupModel();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    tableView = new QTableView(this);

    // Input fields
    authorEdit = new QLineEdit();
    titleEdit = new QLineEdit();
    journalEdit = new QLineEdit();
    pagesEdit = new QLineEdit();
    filterEdit = new QLineEdit();

    yearSpin = new QSpinBox();
    volumeSpin = new QSpinBox();
    issueSpin = new QSpinBox();

    int currentYear = QDate::currentDate().year();

    // Input constraints
    yearSpin->setRange(1900, currentYear);
    volumeSpin->setRange(1, 999);
    issueSpin->setRange(1, 999);

    // Filter options
    filterCombo = new QComboBox();
    filterCombo->addItems({
        "Author",
        "Year",
        "Title",
        "Journal",
        "Volume",
        "Issue"
    });

    // Buttons
    addBtn = new QPushButton("Add");
    removeBtn = new QPushButton("Remove");
    filterBtn = new QPushButton("Filter");
    clearBtn = new QPushButton("Clear");

    mainLayout->addWidget(tableView);

    // Form layout
    QHBoxLayout *formLayout = new QHBoxLayout();
    formLayout->addWidget(authorEdit);
    formLayout->addWidget(yearSpin);
    formLayout->addWidget(titleEdit);
    formLayout->addWidget(journalEdit);
    formLayout->addWidget(volumeSpin);
    formLayout->addWidget(issueSpin);
    formLayout->addWidget(pagesEdit);

    mainLayout->addLayout(formLayout);

    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(removeBtn);

    mainLayout->addLayout(buttonLayout);

    // Filter controls
    QHBoxLayout *filterLayout = new QHBoxLayout();
    filterLayout->addWidget(filterEdit);
    filterLayout->addWidget(filterCombo);
    filterLayout->addWidget(filterBtn);
    filterLayout->addWidget(clearBtn);

    mainLayout->addLayout(filterLayout);

    // Connections
    connect(addBtn, &QPushButton::clicked,
            this, &MainWindow::addArticle);

    connect(removeBtn, &QPushButton::clicked,
            this, &MainWindow::removeArticle);

    connect(filterBtn, &QPushButton::clicked,
            this, &MainWindow::filterTable);

    connect(clearBtn, &QPushButton::clicked,
            this, &MainWindow::clearFilter);
}

void MainWindow::setupModel()
{
    model = new QStandardItemModel(this);

    model->setColumnCount(7);
    model->setHorizontalHeaderLabels({
        "Author",
        "Year",
        "Article Title",
        "Journal Name",
        "Volume",
        "Issue",
        "Pages"
    });

    // Track edits in table
    connect(model, &QStandardItemModel::itemChanged,
            this, &MainWindow::handleItemChange);

    proxy = new QSortFilterProxyModel(this);  // Filtering layer
    proxy->setSourceModel(model);
    proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);

    tableView->setModel(proxy);
    tableView->setSortingEnabled(true);
}

// Checks if a word is valid
bool MainWindow::isValidWord(const QString &word)
{
    if (word.isEmpty())
        return false;

    bool hasLetter = false;
    bool hasDigit = false;

    for (int i = 0; i < word.length(); ++i)
    {
        QChar c = word.at(i);

        if (c.isLetter())
            hasLetter = true;
        else if (c.isDigit())
            hasDigit = true;
        else if (c != '-')
            return false;
    }

    return !(hasLetter && hasDigit);
}

// Validates all input fields before inserting row
bool MainWindow::validateInput()
{
    // AUTHOR validation
    QStringList authorWords = authorEdit->text().split(" ", Qt::SkipEmptyParts);

    for (const QString &w : authorWords)
    {
        if (!isValidWord(w))
        {
            QMessageBox::warning(this, "Invalid Author",
                                 "Author name contains invalid characters.");
            return false;
        }
    }

    // TITLE validation
    QStringList titleWords = titleEdit->text().split(" ", Qt::SkipEmptyParts);

    for (const QString &w : titleWords)
    {
        if (!isValidWord(w))
        {
            QMessageBox::warning(this, "Invalid Title",
                                 "Title words cannot mix letters and numbers.");
            return false;
        }
    }

    // JOURNAL validation
    QStringList journalWords = journalEdit->text().split(" ", Qt::SkipEmptyParts);

    for (const QString &w : journalWords)
    {
        if (!isValidWord(w))
        {
            QMessageBox::warning(this, "Invalid Journal",
                                 "Journal name contains invalid characters.");
            return false;
        }
    }

    // PAGES format validation
    QRegularExpression pagesRegex("^\\d+\\s*-\\s*\\d+$");

    if (!pagesRegex.match(pagesEdit->text()).hasMatch())
    {
        QMessageBox::warning(this, "Invalid Pages",
                             "Pages must be in format 12-15 or 121 - 155.");
        return false;
    }

    return true;
}

// Handles edits directly in the table
void MainWindow::handleItemChange(QStandardItem *item)
{
    if (!item)
        return;

    model->blockSignals(true);  // prevent recursive updates

    QString text = item->text();
    bool valid = true;

    switch (item->column())
    {
    case 0:
    case 2:
    case 3:
    {
        QStringList words = text.split(" ", Qt::SkipEmptyParts);

        for (const QString &w : words)
        {
            if (!isValidWord(w))
            {
                valid = false;
                break;
            }
        }
        break;
    }

    case 1: // year validation
    {
        bool ok;
        int year = text.toInt(&ok);
        int currentYear = QDate::currentDate().year();

        if (!ok || year > currentYear || year < 1900)
        {
            valid = false;
            item->setText(QString::number(currentYear));
        }
        break;
    }

    case 6: // pages validation
    {
        QRegularExpression pagesRegex("^\\d+\\s*-\\s*\\d+$");
        valid = pagesRegex.match(text).hasMatch();
        break;
    }
    }

    if (!valid)
        item->setText("");

    model->blockSignals(false);

    applyRowColors();
}

// Adds article to table
void MainWindow::addArticle()
{
    if (!validateInput())
        return;

    QList<QStandardItem*> row;

    row << new QStandardItem(authorEdit->text());
    row << new QStandardItem(QString::number(yearSpin->value()));
    row << new QStandardItem(titleEdit->text());
    row << new QStandardItem(journalEdit->text());
    row << new QStandardItem(QString::number(volumeSpin->value()));
    row << new QStandardItem(QString::number(issueSpin->value()));
    row << new QStandardItem(pagesEdit->text());

    model->appendRow(row);

    applyRowColors();

    // clear input after insert
    authorEdit->clear();
    titleEdit->clear();
    journalEdit->clear();
    pagesEdit->clear();
}

// Removes selected row
void MainWindow::removeArticle()
{
    QModelIndex index = tableView->currentIndex();

    if (!index.isValid())
        return;

    model->removeRow(proxy->mapToSource(index).row());
}

// Applies filter to table
void MainWindow::filterTable()
{
    QString pattern = filterEdit->text();
    pattern.replace("*", ".*");

    proxy->setFilterKeyColumn(filterCombo->currentIndex());
    proxy->setFilterRegularExpression(
        QRegularExpression(pattern,
                           QRegularExpression::CaseInsensitiveOption)
        );
}

// Clears filter
void MainWindow::clearFilter()
{
    filterEdit->clear();
    proxy->setFilterRegularExpression(QRegularExpression());
}

// Colors rows based on article age
void MainWindow::applyRowColors()
{
    int currentYear = QDate::currentDate().year();

    for (int row = 0; row < model->rowCount(); ++row)
    {
        bool ok;
        int year = model->item(row, 1)->text().toInt(&ok);

        QColor colour = Qt::white;

        if (ok)
        {
            int age = currentYear - year;

            if (age > 10)
                colour = QColor(255, 200, 200);
            else if (age <= 5)
                colour = QColor(200, 255, 200);
        }

        for (int col = 0; col < model->columnCount(); ++col)
        {
            model->item(row, col)->setBackground(colour);
        }
    }
}