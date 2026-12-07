#include "nativefilepicker.h"

#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QInputDialog>
#include <QStandardPaths>
#include <QStringList>

namespace {

QString openFolder() {
    const QString videos = QStandardPaths::writableLocation(QStandardPaths::MoviesLocation);
    return QDir(videos).exists() ? videos : QDir::homePath();
}

QString videoFilter() {
    return QStringLiteral(
        "Video files (*.mp4 *.mkv *.mov *.webm *.avi *.m4v *.mpeg *.mpg);;All files (*)");
}

QString audioFilter() {
    return QStringLiteral(
        "Audio files (*.aac *.flac *.m4a *.mp3 *.ogg *.opus *.wav);;All files (*)");
}

QString mp4Filter() {
    return QStringLiteral("MP4 video (*.mp4)");
}

} // namespace

NativeFilePicker::NativeFilePicker(QObject *parent) : FilePicker(parent) {}

int NativeFilePicker::pickScaleHeight(const QList<int> &scaleHeights) {
    if (scaleHeights.isEmpty())
        return 0;

    QStringList labels;
    labels << QStringLiteral("Original");
    for (const int height : scaleHeights)
        labels << QStringLiteral("%1p").arg(height);

    bool ok = false;
    const QString choice = QInputDialog::getItem(
        nullptr, QStringLiteral("Export Quality"), QStringLiteral("Quality:"),
        labels, 0, false, &ok);
    if (!ok)
        return -1;
    if (choice == QStringLiteral("Original"))
        return 0;
    return choice.left(choice.size() - 1).toInt();
}

void NativeFilePicker::openVideo() {
    const QStringList files = QFileDialog::getOpenFileNames(
        nullptr, QStringLiteral("Open Video Files"), openFolder(), videoFilter());
    if (files.isEmpty())
        return;

    QList<QUrl> urls;
    urls.reserve(files.size());
    for (const QString &file : files)
        urls << QUrl::fromLocalFile(file);
    emit openSelected(urls);
}

void NativeFilePicker::openAudio() {
    const QString file = QFileDialog::getOpenFileName(
        nullptr, QStringLiteral("Open Audio File"), openFolder(), audioFilter());
    if (file.isEmpty())
        return;
    emit audioSelected(QUrl::fromLocalFile(file));
}

void NativeFilePicker::exportVideo(const QUrl &suggestedUrl, double start, double end,
                                   const QList<int> &scaleHeights) {
    const QFileInfo target(suggestedUrl.toLocalFile());
    const QString file = QFileDialog::getSaveFileName(
        nullptr, QStringLiteral("Save Video File"), target.absoluteFilePath(), mp4Filter());
    if (file.isEmpty())
        return;

    const int scaleHeight = pickScaleHeight(scaleHeights);
    if (scaleHeight < 0)
        return;
    emit exportSelected(QUrl::fromLocalFile(file), start, end, scaleHeight);
}

void NativeFilePicker::exportMerged(const QUrl &suggestedUrl,
                                    const QList<int> &scaleHeights) {
    const QFileInfo target(suggestedUrl.toLocalFile());
    const QString file = QFileDialog::getSaveFileName(
        nullptr, QStringLiteral("Save Merged Video"), target.absoluteFilePath(), mp4Filter());
    if (file.isEmpty())
        return;

    const int scaleHeight = pickScaleHeight(scaleHeights);
    if (scaleHeight < 0)
        return;
    emit exportMergedSelected(QUrl::fromLocalFile(file), scaleHeight);
}

void NativeFilePicker::exportBatch(const QUrl &suggestedUrl, int clipCount,
                                   const QList<int> &scaleHeights) {
    const QFileInfo target(suggestedUrl.toLocalFile());
    const QString file = QFileDialog::getSaveFileName(
        nullptr, QStringLiteral("Export %1 Clips").arg(clipCount),
        target.absoluteFilePath(), mp4Filter());
    if (file.isEmpty())
        return;

    const int scaleHeight = pickScaleHeight(scaleHeights);
    if (scaleHeight < 0)
        return;
    emit exportBatchSelected(QUrl::fromLocalFile(file), scaleHeight);
}
