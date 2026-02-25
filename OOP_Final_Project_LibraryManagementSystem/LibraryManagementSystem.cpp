#include "LibraryManagementSystem.h"
#include <QStringList>
#include <QMessageBox>
#include <QInputDialog>

using namespace std;

LibraryManagementSystem::LibraryManagementSystem(shared_ptr<LibraryController> controller, QWidget* parent)
    : QWidget(parent), controller(std::move(controller))
{
    ui.setupUi(this);
    populateBookList();

    connect(ui.addButton, &QPushButton::clicked, this, &LibraryManagementSystem::on_addButton_clicked);
    connect(ui.removeButton, &QPushButton::clicked, this, &LibraryManagementSystem::on_removeButton_clicked);
    connect(ui.undoButton, &QPushButton::clicked, this, &LibraryManagementSystem::on_undoButton_clicked);
    connect(ui.redoButton, &QPushButton::clicked, this, &LibraryManagementSystem::on_redoButton_clicked);
    connect(ui.updateButton, &QPushButton::clicked, this, &LibraryManagementSystem::on_updateButton_clicked);
    connect(ui.filterButton, &QPushButton::clicked, this, &LibraryManagementSystem::on_filterButton_clicked);
}

LibraryManagementSystem::~LibraryManagementSystem() {}

void LibraryManagementSystem::populateBookList() {
    ui.bookListWidget->clear();

    auto books = controller->getAllBooks();
    for (const auto& book : books) {
        QString itemText = QString::fromStdString(
            book.getTitle() + " | " + book.getAuthor() + " | ISBN: " + book.getISBN() + " | Year: " + to_string(book.getYear())
        );

        ui.bookListWidget->addItem(itemText);
    }
}

void LibraryManagementSystem::on_addButton_clicked() {
    QString title = QInputDialog::getText(this, "Add Book", "Title:");
    if (title.isEmpty()) return;

    QString author = QInputDialog::getText(this, "Add Book", "Author:");
    if (author.isEmpty()) return;

    QString isbn = QInputDialog::getText(this, "Add Book", "ISBN:");
    if (isbn.isEmpty()) return;

    int year = QInputDialog::getInt(this, "Add Book", "Year:");

    try {
        Book book(title.toStdString(), author.toStdString(), isbn.toStdString(), year);
        controller->addBook(book);
        populateBookList();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Add Book Error", e.what());
    }
}

void LibraryManagementSystem::on_removeButton_clicked() {
    auto selectedItems = ui.bookListWidget->selectedItems();
    if (selectedItems.empty()) {
        QMessageBox::warning(this, "Remove Book", "No book selected.");
        return;
    }

    QString itemText = selectedItems[0]->text();
    QString isbn = itemText.section("ISBN: ", 1).section(" |", 0, 0).trimmed();

    try {
        controller->removeBook(isbn.toStdString());
        populateBookList();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Remove Book Error", e.what());
    }
}


void LibraryManagementSystem::on_undoButton_clicked() {
    controller->undo();
    populateBookList();
}

void LibraryManagementSystem::on_redoButton_clicked() {
    controller->redo();
    populateBookList();
}

void LibraryManagementSystem::on_updateButton_clicked() {
    QListWidgetItem* selectedItem = ui.bookListWidget->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "Selection Error", "Please select a book to update.");
        return;
    }

    QString selectedText = selectedItem->text();
    QString isbnExtracted = selectedText.section("ISBN: ", 1).section(" |", 0, 0).trimmed();

    Book oldBook;
    try {
        oldBook = controller->getBookByISBN(isbnExtracted.toStdString());
    }
    catch (const exception& e) {
        QMessageBox::critical(this, "Error", "Selected book could not be found.");
        return;
    }

    QString newTitle = QInputDialog::getText(this, "Update Book", "New Title:", QLineEdit::Normal, QString::fromStdString(oldBook.getTitle()));
    if (newTitle.isEmpty()) return;

    QString newAuthor = QInputDialog::getText(this, "Update Book", "New Author:", QLineEdit::Normal, QString::fromStdString(oldBook.getAuthor()));
    if (newAuthor.isEmpty()) return;

    QString newISBN = QInputDialog::getText(this, "Update Book", "New ISBN:", QLineEdit::Normal, QString::fromStdString(oldBook.getISBN()));
    if (newISBN.isEmpty()) return;

    int newYear = QInputDialog::getInt(this, "Update Book", "New Year:", oldBook.getYear());

    try {
        Book updatedBook(newTitle.toStdString(), newAuthor.toStdString(), newISBN.toStdString(), newYear);
        controller->updateBook(updatedBook);
        populateBookList();
    }
    catch (const exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void LibraryManagementSystem::on_filterButton_clicked() {
    QString author = QInputDialog::getText(this, "Filter Books", "Author to filter by:");
    if (author.isEmpty()) return;

    auto filteredBooks = controller->filterByAuthor(author.toStdString());
    ui.bookListWidget->clear();
    for (const auto& book : filteredBooks) {
        QString itemText = QString::fromStdString(
            book.getTitle() + " by " + book.getAuthor() + " (" + book.getISBN() + ", " + to_string(book.getYear()) + ")"
        );
        ui.bookListWidget->addItem(itemText);
    }
}
