#ifndef MIC_WORK_CLIENT_H
#define MIC_WORK_CLIENT_H

#include <QObject>
#include <QThread>

class QAudioSource;
class QIODevice;

// Рабочий объект: живёт в потоке захвата, читает микрофон через QAudioSource.
// Формат: 1 канал, int16, 48 кГц.
class mic_work_client_worker : public QObject
{
    Q_OBJECT
public:
    explicit mic_work_client_worker(QObject *parent = nullptr);
    ~mic_work_client_worker();

public slots:
    void startCapture();
    void stopCapture();

signals:
    // Сырой PCM-поток с микрофона (1 канал, int16, 48 кГц, little-endian)
    void audioFrameReady(const QByteArray &data);
    void errorOccurred(const QString &message);

private slots:
    void onReadyRead();
    void onStateChanged(int state);

private:
    QAudioSource *m_audioSource = nullptr;
    QIODevice    *m_readDevice  = nullptr;
};

// Менеджер: создаёт рабочий объект в отдельном потоке, чтобы захват
// не грузил UI. Сигналы пробрасывает наружу (queued между потоками).
class mic_work_client : public QObject
{
    Q_OBJECT
public:
    explicit mic_work_client(QObject *parent = nullptr);
    ~mic_work_client();

public slots:
    void startCapture();
    void stopCapture();

signals:
    void audioFrameReady(const QByteArray &data);
    void errorOccurred(const QString &message);

private:
    QThread                  m_thread; // поток захвата
    mic_work_client_worker  *m_worker;
};

#endif // MIC_WORK_CLIENT_H