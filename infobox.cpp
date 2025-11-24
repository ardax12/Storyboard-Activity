#include "infobox.h"
#include "ui_infobox.h"

InfoBox::InfoBox(QWidget *parent, QString *word)
    : QDialog(parent), ui(new Ui::InfoBox)
{
    ui->setupUi(this);

    setModal(true);

    if (parent) {
        QRect parentRect = parent->geometry();
        move(parentRect.center() - rect().center());
    }

    ui->word->setText(*word);

    // ----- GIF -----
    QString gifPath = ":/new/images/images/" + *word + ".gif";
    movie = new QMovie(gifPath, QByteArray(), this);
    movie->setCacheMode(QMovie::CacheAll);

    ui->gif->setMovie(movie);
    ui->gif->setScaledContents(true);

    // Display the first frame initially
    movie->jumpToFrame(0);

    // Stop the GIF automatically after playing once
    connect(movie, &QMovie::frameChanged, this, [this]() {
        if (movie->currentFrameNumber() == movie->frameCount() - 1) {
            movie->stop();
        }
    });

    // ----- AUDIO -----
    QString audioPath = "qrc:/new/sounds/audio/" + *word + ".mp3";
    audioOutput = new QAudioOutput(this);
    player = new QMediaPlayer(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    player->setSource(QUrl(audioPath));


    // ----- TEXT -----
    QString examplePath = ":/new/texts/examples/" + *word + ".txt";
    QFile exampleFile(examplePath);
    QString example;

    if (exampleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&exampleFile);
        example = in.readLine().trimmed();
        exampleFile.close();
    }

    ui->example->setText("Example: " +example);

    // ----- BUTTON -----
    connect(ui->pushButton, &QPushButton::clicked,
            this, &InfoBox::onButtonPress);
}

void InfoBox::onButtonPress() {
    player->stop();
    movie->stop();   // reset GIF
    movie->start();  // play animation
    player->play();  // play audio
}



InfoBox::~InfoBox()
{
    delete ui;
}
