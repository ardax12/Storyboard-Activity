#include "endscreen.h"
#include "ui_endscreen.h"

EndScreen::EndScreen(QWidget *parent, int percentage, QStringList* wrongWords,
                     QTime* remainigTime, QString text)
    : QWidget(parent)
    , ui(new Ui::EndScreen)
{
    ui->setupUi(this);

    // Lowercase + replace ’ with '
    QStringList lowerWrongWords;
    for (const QString &w : *wrongWords) {
        lowerWrongWords << w.toLower().replace(QChar(0x2019), '\'');
    }
    model->setStringList(lowerWrongWords);
    ui->listView->setModel(model);

    QString formatted = text.toHtmlEscaped();
    formatted.replace("\n", "<br>");

    for (const QString &w : *wrongWords) {
        QString escaped = QRegularExpression::escape(w);

        QRegularExpression re("\\b" + escaped + "\\b",
                              QRegularExpression::CaseInsensitiveOption);

        QRegularExpressionMatchIterator it = re.globalMatch(formatted);
        int offset = 0;

        while (it.hasNext()) {
            QRegularExpressionMatch m = it.next();
            int start = m.capturedStart();
            int end   = m.capturedEnd();
            QString matchedText = m.captured(0);
            QString replacement =
                "<span style=\"color:red; font-weight:bold;\">" + matchedText + "</span>";
            formatted.replace(start + offset, end - start, replacement);
            offset += replacement.length() - (end - start);
        }
    }

    ui->textBrowser->setHtml(formatted);

    ui->lcdNumber->display(percentage);
    ui->timeEdit->setTime(*remainigTime);

    connect(ui->pushButton, &QPushButton::clicked,
            this, &EndScreen::onButtonPress);

    connect(ui->listView, &QListView::doubleClicked,
            this, &EndScreen::onItemDoubleClicked);
}

void EndScreen::onButtonPress(){
    StartMenu* menu = new StartMenu();
    menu->show();
    this->close();
}

void EndScreen::onItemDoubleClicked(const QModelIndex &index)
{
    if (!index.isValid())
        return;

    QString itemText = model->data(index, Qt::DisplayRole).toString();

    InfoBox box(this, &itemText);
    box.exec();
}

EndScreen::~EndScreen()
{
    delete ui;
}
