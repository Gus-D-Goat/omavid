#pragma once

#include <QList>
#include <QUrl>

#include "filepicker.h"

// Fallback/native file picker using Qt's file dialogs. Used on platforms
// without the XDG desktop portal (e.g. Windows/macOS).
class NativeFilePicker : public FilePicker {
    Q_OBJECT

public:
    explicit NativeFilePicker(QObject *parent = nullptr);

    void openVideo() override;
    void openAudio() override;
    void exportVideo(const QUrl &suggestedUrl, double start, double end,
                     const QList<int> &scaleHeights) override;
    void exportMerged(const QUrl &suggestedUrl,
                      const QList<int> &scaleHeights) override;
    void exportBatch(const QUrl &suggestedUrl, int clipCount,
                     const QList<int> &scaleHeights) override;

private:
    static int pickScaleHeight(const QList<int> &scaleHeights);
};
