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

        // Окно вывода пришедших сообщений
        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            Label {
                id: messagesView
                width: parent.width
                textFormat: Text.RichText
                wrapMode: Text.Wrap
                text: ""
            }
        }

        // Вывод ошибок из udp_multimedia_work в окно сообщений
        Connections {
            target: udpWorker
            function onErrorOccurred(message) {
                messagesView.text += '<font color="red">Ошибка: ' + message + '</font><br>';
            }
        }

        // Поле ввода + кнопка «Отправить» рядом с ним
        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: inputField
                Layout.fillWidth: true
                placeholderText: qsTr("Введите сообщение")
            }

            Button {
                text: qsTr("Отправить")
                onClicked: {
                    if (inputField.text.length > 0) {
                        messagesView.text += inputField.text + "<br>";
                        inputField.clear();
                        inputField.focus = true;
                    }
                }
            }
        }
    }
}
