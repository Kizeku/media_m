import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 8

        // Окно логов: ошибки, подключения, размер передаваемых данных
        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            Label{
                id: logView
                width: parent.width
                textFormat: Text.RichText
                wrapMode: Text.Wrap
                text: ""
            }
        }

        // Логи UDP: ошибки и размер принятых данных
        Connections {
            target: udpWorker
            function onErrorOccurred(message) {
                logView.text += '<font color="red">Ошибка UDP: ' + message + '</font><br>';
            }
            function onStreamReceived(data, sender, senderPort) {
                logView.text += 'UDP приём: ' + data.length + ' байт от ' + sender + ':' + senderPort + '<br>';
            }
        }

        // Логи TCP: ошибки, подключение, размер принятых данных
        Connections {
            target: tcpWorker
            function onErrorTcpSocket(message) {
                logView.text += '<font color="red">Ошибка TCP: ' + message + '</font><br>';
            }
            function onSucTcpConnection() {
                logView.text += 'TCP: соединение установлено<br>';
            }
            function onDiscTcpSocket() {
                logView.text += 'TCP: соединение разорвано<br>';
            }
            function onReciveTcpMsg(size) {
                logView.text += 'TCP приём: ' + size + ' байт<br>';
            }
        }
    }
}
