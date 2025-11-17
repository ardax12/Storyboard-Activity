#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QTextCursor>
#include <QTextCharFormat>
#include <QDebug>
#include <QSet>

static QStringList highlightedWords;
static QStringList wrongWords;
static QStringList tokens;
QString hiddenText;

MainWindow::MainWindow(QWidget *parent, QString str)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->str = str;

    tokens = str.split(" ");
    tokens.removeDuplicates();

    QRegularExpression re(R"([\p{P}\s])");

    for (int i = 0; i < str.length(); i++) {
        if (re.match(QString(str.at(i))).hasMatch()) {
            hiddenText += str.at(i);
        }
        else
            hiddenText += '_';
    }

    ui->textBrowser->setPlainText(hiddenText);

    model1->setStringList(highlightedWords);
    model2->setStringList(wrongWords);

    ui->correctListView->setModel(model1);
    ui->wrongListView->setModel(model2);

    countdownTimer = new QTimer(this);
    countdownTimer->setInterval(1000);
    countdownTimer->start();


    connect(ui->lineEdit, &QLineEdit::returnPressed, this, [this]() {
        processText(ui->lineEdit->text());
        ui->lineEdit->clear();
    });

    connect(countdownTimer, &QTimer::timeout,
            this, &MainWindow::updateCountdown);

}

void MainWindow::processText(const QString &text)
{
    QString word = text.trimmed();
    if (word.isEmpty())
        return;

    if (highlightedWords.contains(word,Qt::CaseInsensitive))
        return;

    if (!tokens.contains(word,Qt::CaseInsensitive)){
        if(!wrongWords.contains(word,Qt::CaseInsensitive))
            wrongWords << word;
        model2->setStringList(wrongWords);
        if(highlightedWords.size()+ wrongWords.size()!=0){
            int percentage = 100*highlightedWords.size()/(highlightedWords.size()+ wrongWords.size());
            ui->lcdNumber->display(percentage);
        }
        return;
    }

    QString lowerStr = str.toLower();
    QString lowerWord = word.toLower();

    int start = 0;
    while (true) {
        int idx = lowerStr.indexOf(lowerWord, start);
        if (idx == -1)
            break;

        for (int i = 0; i < word.length(); i++) {
            hiddenText[idx + i] = str[idx + i];  // keep original case
        }

        start = idx + lowerWord.length();
    }

    // Update UI
    ui->textBrowser->setPlainText(hiddenText);

    highlightedWords << word;
    model1->setStringList(highlightedWords);
    if(highlightedWords.size()+ wrongWords.size()!=0){
        percentage = 100*highlightedWords.size()/(highlightedWords.size()+ wrongWords.size());
        ui->lcdNumber->display(percentage);
    }

    if(tokens.length() == highlightedWords.length()){
        countdownTimer->stop();
        QTime t = ui->timeEdit->time();
        EndScreen *end = new EndScreen(nullptr,percentage,&wrongWords,&t);
        end->show();
        this->close();
    }

}

void MainWindow::updateCountdown()
{
    QTime t = ui->timeEdit->time();

    if (t == QTime(0,0,0)) {
        countdownTimer->stop();
        EndScreen *end = new EndScreen(nullptr,percentage,&wrongWords,&t);
        end->show();
        this->close();
    }

    t = t.addSecs(-1);
    ui->timeEdit->setTime(t);
}

MainWindow::~MainWindow()
{
    delete ui;
}
