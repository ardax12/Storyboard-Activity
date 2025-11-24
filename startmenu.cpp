#include "startmenu.h"
#include "ui_startmenu.h"
#include "mainwindow.h"

QString text = "Rose: Jack?\nJack: What?\nRose: Do you know what day it is tomorrow?\nJack: April thirtieth. Is there something special about it?";
QString text2 ="Sarah: Hi, Todd. \nTodd: Hey, Sarah. How are you? \nSarah: Good. How are you? \nTodd: Not bad. \nSarah: So I heard you are from San Francisco. \nTodd: That’s right. Yeah, I was born there and I lived in the city for many years. \nSarah: Cool. What is the most interesting thing about your city? \nTodd: Well, San Francisco has many interesting things, but the most interesting thing is probably the architecture. There’s lots of very unique buildings. And the most unique building is probably the Trans-America building. It’s a building like a pyramid. It’s nice. \nSarah: Well, that’s really cool. \nTodd: Uh-hmm. \nSarah: What is the most expensive area in San Francisco? \nTodd: Well, it is very, very expensive. The most expensive area is a place called Pacific Heights, and it’s on the highest hill in San Francisco and it overlooks the Bay. It’s a really, really beautiful place. \nSarah: Hmm.\nTodd: That area by far has the best views of the city. \nSarah: Hmm, what is the most beautiful place in San Francisco? \nTodd: Well, actually the most beautiful place is outside the city. It’s a place called Muir Woods. And it has the tallest trees in the world, and some of these trees are really old. They are the oldest trees in North America. Some of them are over two thousand years old. \nSarah: Wow. It sounds like some place I would like to see. So it sounds really expensive. Where is the cheapest place to live? \nTodd: The cheapest place to live is a place called Sunset. And Sunset is on the west side, and the houses are kind of old and they’re a little bit cheap. But one thing about Sunset is it has the nicest view of the ocean, and you could watch the sunset every night. That’s why it’s called the Sunset area. \nSarah: Hmm. If I wanted to go there, when is the best time to visit? \nTodd: Well, the best time is probably in the fall because that’s when the weather is the nicest. It’s not too cold, and it’s not too hot. And it doesn’t rain that much. \nSarah: So when would be the worst time to visit? \nTodd: The worst time to visit would be probably February and March, because February and March are the coldest and wettest months. So – well, March isn’t that cold but sometimes it’s wet, so it rains a lot. \nSarah: Wow. That sounds really great. I want to go there. \nTodd: Yeah, you should. It's a great place.";

StartMenu::StartMenu(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StartMenu)
{
    ui->setupUi(this);

    ui->comboBox->addItem("Tutorial, 15 Seconds",text);
    ui->comboBox->addItem("Activity, 3 minutes",text2);

    connect(ui->pushButton, &QPushButton::clicked,
            this, &StartMenu::onStartClicked);
}

StartMenu::~StartMenu() { delete ui; }

void StartMenu::onStartClicked()
{
    int timer = 180;

    if(ui->comboBox->currentText() == "Tutorial, 15 Seconds")
        timer = 15;

    MainWindow *main = new MainWindow(nullptr, ui->comboBox->currentData().toString(),timer);
    main->show();
    this->close();
}
