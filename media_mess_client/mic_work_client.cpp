#include "mic_work_client.h"

#include <QAudioSource>
#include <QAudioFormat>
#include <QIODevice>
#include <QByteArray>

// ---------------------------------------------------------------------------
// Рабочий объект (поток захвата)
// ---------------------------------------------------------------------------

mic_work_client_worker::mic_work_client_worker(QObject *parent)
    : QObject(parent)
{
}

mic_work_client_worker::~mic_work_client_worker()
{
    stopCapture();
}

void mic_work_client_worker::startCapture()
{
    if (m_audioSource) {
        return; // захват уже запущен
    }

    // Формат: 1 канал, int16, 48 кГц
    QAudioFormat format;
    format.setSampleRate(48000);
    format.setChannelCount(1);
    format.setSampleFormat(QAudioFormat::Int16);
    format.setSampleSize(16);
    format.setByteOrder(QAudioFormat::LittleEndian);

    // Устройством по умолчанию
    m_audioSource = new QAudioSource(format, this);
    connect(m_audioSource, &QAudioSource::stateChanged,
            this, &mic_work_client_worker::onStateChanged);

    // Pull-режим: start() возвращает открытый QIODevice для чтения
    m_readDevice = m_audioSource->start();
    if (!m_readDevice) {
        emit errorOccurred(QStringLiteral("Не удалось запустить захват микрофона"));
        return;
    }

    connect(m_readDevice, &QIODevice::readyRead,
            this, &mic_work_client_worker::onReadyRead);
}

void mic_work_client_worker::stopCapture()
{
    if (m_audioSource) {
        m_audioSource->stop();
        m_audioSource->disconnect(this);
        m_audioSource->deleteLater();
        m_audioSource = nullptr;
    }
    // указатель на устройство недействителен после остановки
    m_readDevice = nullptr;
}

void mic_work_client_worker::onReadyRead()
{
    if (!m_audioSource || !m_readDevice) {
        return;
    }

    const qint64 maxLength = m_audioSource->bytesAvailable();
    if (maxLength <= 0) {
        return;
    }

    QByteArray buffer(static_cast<int>(maxLength), 0);
    const qint64 bytesRead = m_readDevice->read(buffer.data(), maxLength);
    if (bytesRead > 0) {
        buffer.resize(static_cast<int>(bytesRead));
        emit audioFrameReady(buffer);
    }
}

void mic_work_client_worker::onStateChanged(int state)
{
    // при ошибке источник переходит в StoppedState
    if (state == static_cast<int>(QtAudio::StoppedState)
        && m_audioSource && m_audioSource->error() != QtAudio::NoError) {
        emit errorOccurred(QStringLiteral("Ошибка микрофона (код %1)")
                               .arg(static_cast<int>(m_audioSource->error())));
    }
}

// ---------------------------------------------------------------------------
// Менеджер (живёт в потоке UI)
// ---------------------------------------------------------------------------

mic_work_client::mic_work_client(QObject *parent)
    : QObject(parent)
    , m_worker(nullptr)
{
    m_worker = new mic_work_client_worker;
    m_worker->moveToThread(&m_thread);

    // Сигналы рабочего объекта пробрасываем наружу (queued между потоками)
    connect(m_worker, &mic_work_client_worker::audioFrameReady,
            this, &mic_work_client::audioFrameReady);
    connect(m_worker, &mic_work_client_worker::errorOccurred,
            this, &mic_work_client::errorOccurred);
}

mic_work_client::~mic_work_client()
{
    stopCapture(); // останавливает поток и ждёт его завершения
    delete m_worker;
}

void mic_work_client::startCapture()
{
    if (!m_thread.isRunning()) {
        m_thread.start();
    }
    QMetaObject::invokeMethod(m_worker, "startCapture", Qt::QueuedConnection);
}

void mic_work_client::stopCapture()
{
    if (m_thread.isRunning()) {
        QMetaObject::invokeMethod(m_worker, "stopCapture", Qt::QueuedConnection);
        m_thread.quit();
        m_thread.wait();
    }
}