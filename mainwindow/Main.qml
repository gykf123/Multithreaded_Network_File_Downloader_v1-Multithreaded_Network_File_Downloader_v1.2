import QtQuick
import QtQuick.Controls
import Qt.labs.folderlistmodel 1.1

ApplicationWindow {
    id: window
    width: 800
    height: 560
    visible: true
    title: qsTr("多线程文件下载器")

    property int selectedIndex: -1

    Column {
        anchors.fill: parent
        spacing: 8
        padding: 12

        Row {
            spacing: 8
            TextField {
                id: urlField
                placeholderText: "输入下载地址"
                Layout.fillWidth: true
            }
            Button {
                text: "添加下载"
                onClicked: {
                    if (urlField.text.length > 0) {
                        downloadManager.addDownload(urlField.text)
                        urlField.text = ""
                    }
                }
            }
        }

        Row {
            spacing: 12
            Label { text: "并发下载上限:" }
            SpinBox { from:1; to:16; value: downloadManager.maxConcurrent; onValueChanged: downloadManager.setMaxConcurrent(value) }
            Label { text: "保存目录:" }
            Button { text: downloadManager.savePath.length>0 ? downloadManager.savePath : "选择目录"; onClicked: folderDialog.open() }
            FolderDialog { id: folderDialog; onAccepted: downloadManager.setSavePath(folderDialog.folder) }
        }

        ListView {
            id: listView
            model: downloadManager.downloads
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            clip: true
            delegate: Rectangle {
                width: parent.width
                height: 72
                color: index % 2 === 0 ? "#f7f7f7" : "#ffffff"
                border.width: selectedIndex === index ? 2 : 0
                Row {
                    anchors.fill: parent
                    anchors.margins: 8
                    spacing: 12
                    Column {
                        width: parent.width - 260
                        Text { text: model.url; elide: Text.ElideRight }
                        ProgressBar { value: model.progress / 100.0; anchors.right: parent.right }
                    }
                    Column {
                        spacing: 6
                        Text { text: model.status }
                        Row {
                            spacing: 6
                            Button { text: "暂停"; onClicked: downloadManager.pause(index) }
                            Button { text: "恢复"; onClicked: downloadManager.resume(index) }
                            Button { text: "取消"; onClicked: model.cancel() }
                        }
                    }
                }
                MouseArea { anchors.fill: parent; onClicked: selectedIndex = index }
            }
        }
    }
}
