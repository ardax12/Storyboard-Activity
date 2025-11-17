#include "endscreen.h"
#include "ui_endscreen.h"

EndScreen::EndScreen(QWidget *parent, int percentage, QStringList* wrongWords, QTime* remainigTime, QString text)
    : QWidget(parent)
    , ui(new Ui::EndScreen)
{
    ui->setupUi(this);

    model->setStringList(*wrongWords);
    ui->listView->setModel(model);

    connect(ui->pushButton, &QPushButton::clicked,
            this, &EndScreen::onButtonPress);

    ui->textBrowser->setPlainText(text);

}

void EndScreen::onButtonPress(){
    StartMenu* menu = new StartMenu();
    menu->show();
    this->close();
}

EndScreen::~EndScreen()
{
    delete ui;
}
