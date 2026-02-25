#pragma once

#include <QtWidgets/QWidget>
#include "ui_LibraryManagementSystem.h"
#include "controller/LibraryController.h"
#include <memory>
#include <QString>
#include <QListWidgetItem>

using namespace std;

class LibraryManagementSystem : public QWidget
{
    Q_OBJECT

public:
    LibraryManagementSystem(shared_ptr<LibraryController> controller, QWidget* parent = nullptr);
    ~LibraryManagementSystem();

private:
    Ui::LibraryManagementSystemClass ui;
    shared_ptr<LibraryController> controller;

    void populateBookList();

private slots:
    void on_addButton_clicked();
    void on_removeButton_clicked();
    void on_undoButton_clicked();
    void on_redoButton_clicked();
    void on_updateButton_clicked();
    void on_filterButton_clicked();
};
