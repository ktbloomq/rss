#include "QStringList"
#include "QMessageBox"
#include "articlewidget.h"
#include "ui_articlewidget.h"
#include <mpv/client.h>
#include <clocale>

ArticleWidget::ArticleWidget(QWidget *parent, Post* post): 
    QFrame(parent),
    ui(new Ui::ArticleWidget),
    post(post),
    mediaProcess(new QProcess(this))
{
    ui->setupUi(this);
    ui->title->setText(post->title);
    ui->description->setText(post->description);
    ui->published->setText(post->published.date().toString());
    connect(ui->playButton, &QPushButton::clicked, this, &ArticleWidget::openMedia);

    mpv = mpv_create();
    if (!mpv) {
        throw std::runtime_error("can't create mpv instance");
    }
}

ArticleWidget::~ArticleWidget()
{
    delete ui;
}

void ArticleWidget::openMedia() {
    if (post->link.isEmpty()) {
        QMessageBox::warning(this, "Error", "No URL provided for this post.");
        return;
    }
    
    const QByteArray linkBA = post->link.toUtf8();
    const char *args[] = {"loadfile", linkBA.data(), NULL};
    
    qint64 wid = ui->openGLWidget->effectiveWinId();
    mpv_set_option(mpv, "wid", MPV_FORMAT_INT64, &wid);
    mpv_set_option_string(mpv, "vo", "libmpv");

    if (mpv_initialize(mpv) < 0) {
        throw std::runtime_error("mpv failed to initialize");
    }

    mpv_command_async(mpv, 0, args);
}