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
    // Read the whole txt into a QString, then split into example and meaning (first and second lines).
    QString examplePath = ":/new/texts/examples/" + *word + ".txt";
    QFile exampleFile(examplePath);

    // This QString will contain the entire file contents (including newlines).
    QString fileContent;

    // Individual values you probably want to use separately:
    QString exampleLine; // line 1 (example sentence)
    QString meaningLine; // line 2 (dictionary meaning)

    if (exampleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&exampleFile);
        // Read entire file into a QString
        fileContent = in.readAll();
        exampleFile.close();

        // Normalize line breaks and split
        QStringList lines = fileContent.split(QRegularExpression("[\r\n]"), Qt::SkipEmptyParts);

        if (!lines.isEmpty())
            exampleLine = lines.value(0).trimmed();
        if (lines.size() > 1)
            meaningLine = lines.value(1).trimmed();


        if (!meaningLine.isEmpty()) {
            int idx = 0;
            while (idx < meaningLine.size() && !meaningLine[idx].isLetter())
                ++idx;
            if (idx < meaningLine.size()) {
                meaningLine[idx] = meaningLine[idx].toUpper();
            }
        }
    }

    ui->example->setText("Example: " + exampleLine);

    // Or append meaning to the example field:
    if (!meaningLine.isEmpty()) {
        ui->meaning->setText("Meaning: " + meaningLine);
    }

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
