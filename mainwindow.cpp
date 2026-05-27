#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

MainWindow ::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui ::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("To-do List");
    loadTasks();
}

MainWindow ::~MainWindow()
{
    delete ui;
}

void MainWindow::on_addButton_clicked()
{
    QString text = ui->inputField->text().trimmed();
    if (text.isEmpty())
        return;

    QListWidgetItem *item = new QListWidgetItem(text);
    item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
    item->setCheckState(Qt::Unchecked);
    ui->listWidget->addItem(item);

    ui->inputField->clear();
    saveTasks();
}

void MainWindow::on_deleteButton_clicked()
{
    QListWidgetItem *item = ui->listWidget->currentItem();
    if (!item)
        return;

    delete ui->listWidget->takeItem(ui->listWidget->row(item));
    saveTasks();
}

void MainWindow::on_listWidget_itemChanged(QListWidgetItem *item)
{
    Q_UNUSED(item);
    saveTasks();
}

void MainWindow::saveTasks()
{
    QJsonArray array;
    for (int i = 0; i < ui->listWidget->count(); i++)
    {
        QListWidgetItem *item = ui->listWidget->item(i);
        QJsonObject obj;
        obj["text"] = item->text();
        obj["checked"] = (item->checkState() == Qt::Checked);
        array.append(obj);
    }

    QFile file("tasks.json");
    if (file.open(QIODevice::WriteOnly))
    {
        file.write(QJsonDocument(array).toJson());
        file.close();
    }
}

void MainWindow::loadTasks()
{
    QFile file("tasks.json");
    if (!file.open(QIODevice::ReadOnly))
        return;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    QJsonArray array = doc.array();
    for (const QJsonValue &val : array)
    {
        QJsonObject obj = val.toObject();
        QListWidgetItem *item = new QListWidgetItem(obj["text"].toString());
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(obj["checked"].toBool() ? Qt::Checked : Qt::Unchecked);
        ui->listWidget->addItem(item);
    }
}