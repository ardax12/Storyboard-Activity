#ifndef INFOBOX_H
#define INFOBOX_H

#include <QWidget>
#include <QMovie>
#include <QtMultimedia/QMediaPlayer>
#include <QDialog>
#include <QAudioOutput>
#include <QFile>

namespace Ui {
class InfoBox;
}

class InfoBox : public QDialog
{
    Q_OBJECT

public:
    explicit InfoBox(QWidget *parent = nullptr, QString* word = nullptr);
    ~InfoBox();

private slots:
    void onButtonPress();

private:
    Ui::InfoBox *ui;
    QMovie *movie;
    QMediaPlayer *player;
    QAudioOutput *audioOutput;


};

#endif // INFOBOX_H
