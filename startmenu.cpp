#include "startmenu.h"
#include "ui_startmenu.h"
#include "mainwindow.h"

QString text = "Nehir seni çok çok seviyorum";
QString text2 ="Lorem Ipsum is simply dummy text of the printing and typesetting industry. Lorem Ipsum has been the industry's standard dummy text ever since the 1500s, when an unknown printer took a galley of type and scrambled it to make a type specimen book. It has survived not only five centuries, but also the leap into electronic typesetting, remaining essentially unchanged. It was popularised in the 1960s with the release of Letraset sheets containing Lorem Ipsum passages, and more recently with desktop publishing software like Aldus PageMaker including versions of Lorem Ipsum.";

StartMenu::StartMenu(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StartMenu)
{
    ui->setupUi(this);

    ui->comboBox->addItem("text 1",text);
    ui->comboBox->addItem("text 2",text2);

    connect(ui->pushButton, &QPushButton::clicked,
            this, &StartMenu::onStartClicked);

}

StartMenu::~StartMenu() { delete ui; }

void StartMenu::onStartClicked()
{

    MainWindow *main = new MainWindow(nullptr, ui->comboBox->currentData().toString());
    main->show();
    this->close();  // close menu
}
