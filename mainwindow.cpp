#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QTextCursor>
#include <QTextCharFormat>
#include <QDebug>
#include <QSet>
#include <QRegularExpression>
#include <QMap>

QString normalize(const QString &input) {
    QString output;
    for (QChar ch : input) {
        if (ch.isLetterOrNumber())
            output += ch.toLower();
    }
    return output;
}

MainWindow::MainWindow(QWidget *parent, QString str,int time)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->str = str;
    originalStr = str;

    QStringList rawTokens = str.split(QRegularExpression("[^\\w'’]+"), Qt::SkipEmptyParts);

    QSet<QString> tokenSet;
    normToOriginalToken.clear(); // QMap<QString, QString>
    for (const QString& word : rawTokens) {
        QString nw = normalize(word);
        if (!nw.isEmpty()) {
            tokenSet.insert(nw);
            normToOriginalToken[nw] = word;
        }
    }
    tokens = QStringList(tokenSet.begin(), tokenSet.end());

    hiddenText.clear();
    for (int i = 0; i < str.length(); i++) {
        if (str[i].isLetterOrNumber())
            hiddenText += '_';
        else
            hiddenText += str[i];
    }
    ui->textBrowser->setPlainText(hiddenText);

    model1->setStringList(highlightedWords);
    model2->setStringList(wrongWords);
    ui->correctListView->setModel(model1);
    ui->wrongListView->setModel(model2);

    localTime = new QTime(0, time/60, time%60);
    ui->timeEdit->setTime(*localTime);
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

void remove(QStringList& list, const QStringList& toDelete){
    QStringListIterator i(toDelete);
    while(i.hasNext()){
        list.removeAll(i.next());
    }
}

void MainWindow::processText(const QString &text)
{
    QString word = text.trimmed();
    if (word.isEmpty())
        return;

    QString normWord = normalize(word);
    if (normWord.isEmpty())
        return;

    for (const QString& hw : highlightedWords)
        if (normalize(hw) == normWord)
            return;

    if (!tokens.contains(normWord, Qt::CaseSensitive)) {
        // Only add new wrong words
        for (const QString& ww : wrongWords)
            if (normalize(ww) == normWord)
                return;
        wrongWords << word;
        model2->setStringList(wrongWords);
        if (highlightedWords.size() + wrongWords.size() != 0) {
            int percentage = 100 * highlightedWords.size() / (highlightedWords.size() + wrongWords.size());
            ui->lcdNumber->display(percentage);
        }
        return;
    }

    auto isWordChar = [](QChar ch) -> bool {
        return ch.isLetterOrNumber() || ch == QChar('\'') || ch == QChar(0x2019);
    };

    int len = str.length();
    for (int i = 0; i < len; ) {
        // skip non-word chars
        while (i < len && !isWordChar(str[i])) ++i;
        int start = i;

        // accumulate a word (letters/digits/' or ’)
        QString found;
        int temp = i;
        while (temp < len && isWordChar(str[temp]))
            found += str[temp++];
        int end = temp;

        if (!found.isEmpty() && normalize(found) == normWord) {
            for (int k = start; k < end; ++k)
                hiddenText[k] = str[k];
        }

        i = end;
    }

    ui->textBrowser->setPlainText(hiddenText);

    highlightedWords << word;
    model1->setStringList(highlightedWords);

    if (highlightedWords.size() + wrongWords.size() != 0) {
        int percentage = 100 * highlightedWords.size() / (highlightedWords.size() + wrongWords.size());
        ui->lcdNumber->display(percentage);
    }
    if (tokens.length() == highlightedWords.length()) {
        countdownTimer->stop();
        QTime t = localTime->addSecs(-(this->ui->timeEdit->time().minute()*60 + this->ui->timeEdit->time().second()));
        QSet<QString> foundNorms;
        for (const QString& hw : highlightedWords)
            foundNorms.insert(normalize(hw));
        QStringList unfoundWords;
        for (const QString& tk : tokens)
            if (!foundNorms.contains(tk))
                unfoundWords << normToOriginalToken[tk];

        // Calculate combined percentage
        int foundWords      = highlightedWords.size();
        int totalWords      = tokens.size();
        int correctWords    = highlightedWords.size();
        int wrongWordsCount = wrongWords.size();
        int guessedWords    = correctWords + wrongWordsCount;

        float foundRate     = (totalWords == 0) ? 0.0f : static_cast<float>(foundWords) / totalWords;
        float guessRate     = (guessedWords == 0) ? 0.0f : static_cast<float>(correctWords) / guessedWords;
        float score         = ((foundRate + guessRate) / 2.0f) * 100.0f;
        int percentage      = qRound(score);

        EndScreen *end = new EndScreen(nullptr, percentage, &unfoundWords, &t, originalStr);
        end->show();
        this->close();
    }
}

void MainWindow::updateCountdown()
{
    QTime t = ui->timeEdit->time();
    if (t == QTime(0,0,0)) {
        countdownTimer->stop();
        QSet<QString> foundNorms;
        for (const QString& hw : highlightedWords)
            foundNorms.insert(normalize(hw));
        QStringList unfoundWords;
        for (const QString& tk : tokens)
            if (!foundNorms.contains(tk))
                unfoundWords << normToOriginalToken[tk];

        int foundWords      = highlightedWords.size();
        int totalWords      = tokens.size();
        int correctWords    = highlightedWords.size();
        int wrongWordsCount = wrongWords.size();
        int guessedWords    = correctWords + wrongWordsCount;

        float foundRate     = (totalWords == 0) ? 0.0f : static_cast<float>(foundWords) / totalWords;
        float guessRate     = (guessedWords == 0) ? 0.0f : static_cast<float>(correctWords) / guessedWords;
        float score         = ((foundRate + guessRate) / 2.0f) * 100.0f;
        int percentage      = qRound(score);

        EndScreen *end = new EndScreen(nullptr, percentage, &unfoundWords, localTime, originalStr);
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
