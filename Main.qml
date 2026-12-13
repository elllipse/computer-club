
import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import QtQuick.Dialogs

ApplicationWindow {
    id: window

    width: 1100
    height: 720
    minimumWidth: 850
    minimumHeight: 600
    visible: true
    title: "Computer Club"
    color: "#171923"

    property string page: "home"
    property var computers: []
    property var rates: []
    property var bookings: []
    property var history: []
    property var adminBookings: []
    property var filteredAdminBookings: []
    property string bookingSearchText: ""
    property var sessionClients: []
    property var activeSessions: []
    property var availableComputers: []
    property var sessionStats: ({
        totalRevenue: 0,
        totalSessions: 0,
        revenueByDay: [],
        computerOccupancy: []
    })

    property int editingComputerId: 0
    property int editingRateId: 0

    function computerStatusName(status) {
        if (status === 0) return "Свободен"
        if (status === 1) return "Занят"
        return "Не работает"
    }

    function clearComputerForm() {
        editingComputerId = 0
        computerNameField.clear()
        computerSpecsField.clear()
        computerStatusBox.currentIndex = 0
    }

    function clearRateForm() {
        editingRateId = 0
        rateNameField.clear()
        ratePriceField.text = "100"
        rateDescriptionField.clear()
    }

    function refreshSessionsData() {
        if (!appController.isAdmin) {
            sessionClients = []
            activeSessions = []
            availableComputers = []
            return
        }

        sessionClients = appController.getClientsForAdmin()
        activeSessions = appController.getActiveSessionsForAdmin()
        availableComputers = computers.filter(function(computer) {
            return Number(computer.status) === 0
        })
    }

    function countComputersByStatus(status) {
        var count = 0
        for (var i = 0; i < computers.length; ++i) {
            if (Number(computers[i].status) === status)
                count++
        }
        return count
    }

    function countBookingsByStatus(status) {
        var count = 0
        for (var i = 0; i < adminBookings.length; ++i) {
            if (adminBookings[i].status === status)
                count++
        }
        return count
    }

    function calculateOccupancyPercent() {
        if (computers.length === 0)
            return 0
        return countComputersByStatus(1) / computers.length * 100
    }

    function localIsoDateTime(date) {
        var year = date.getFullYear()
        var month = String(date.getMonth() + 1).padStart(2, "0")
        var day = String(date.getDate()).padStart(2, "0")
        var hours = String(date.getHours()).padStart(2, "0")
        var minutes = String(date.getMinutes()).padStart(2, "0")
        var seconds = String(date.getSeconds()).padStart(2, "0")
        return year + "-" + month + "-" + day + "T" +
               hours + ":" + minutes + ":" + seconds + ".000"
    }

    function refreshSessionStatistics() {
        if (!appController.isAdmin) {
            sessionStats = ({
                totalRevenue: 0,
                totalSessions: 0,
                revenueByDay: [],
                computerOccupancy: []
            })
            return
        }

        var from = "2000-01-01T00:00:00.000"
        var to = localIsoDateTime(new Date())
        var result = appController.getSessionStatistics(from, to)

        sessionStats = result || ({
            totalRevenue: 0,
            totalSessions: 0,
            revenueByDay: [],
            computerOccupancy: []
        })
    }

    property date selectedDate: new Date()
    property int selectedMonth: new Date().getMonth()
    property int selectedYear: new Date().getFullYear()

    function refreshData() {
        computers = appController.getComputers()
        rates = appController.getRates()
        bookings = appController.getMyBookings()
        history = appController.getBookingHistory()

        if (appController.isAdmin) {
            adminBookings = appController.getAllBookingsForAdmin()
            applyBookingSearch()
            refreshSessionStatistics()
            refreshSessionsData()
        }
    }

    function formatDate(date) {
        var day = String(date.getDate()).padStart(2, "0")
        var month = String(date.getMonth() + 1).padStart(2, "0")
        return day + "." + month + "." + date.getFullYear()
    }

    function isoDateTime() {
        var day = String(selectedDate.getDate()).padStart(2, "0")
        var month = String(selectedDate.getMonth() + 1).padStart(2, "0")
        var year = selectedDate.getFullYear()

        return year + "-" + month + "-" + day +
               "T" + timeBox.currentText + ":00"
    }

    function changeMonth(value) {
        var date = new Date(selectedYear, selectedMonth + value, 1)
        selectedMonth = date.getMonth()
        selectedYear = date.getFullYear()
    }

    function refreshAdminBookings() {
        adminBookings = appController.getAllBookingsForAdmin()
        applyBookingSearch()
    }

    // Поиск заявок по клиенту, дате посещения или компьютеру
    function applyBookingSearch() {
        var query = bookingSearchText.trim().toLocaleLowerCase()
        if (query.length === 0) {
            filteredAdminBookings = adminBookings.slice(0)
            return
        }

        filteredAdminBookings = adminBookings.filter(function(booking) {
            var client = String(booking.userName || "").toLocaleLowerCase()
            var email = String(booking.email || "").toLocaleLowerCase()
            var computer = String(booking.computerName || "").toLocaleLowerCase()
            var date = String(booking.startTime || "").toLocaleLowerCase()

            return client.indexOf(query) !== -1 ||
                   email.indexOf(query) !== -1 ||
                   computer.indexOf(query) !== -1 ||
                   date.indexOf(query) !== -1
        })
    }

    Connections {
        target: appController

        function onUserChanged() {
            if (appController.loggedIn) {
                window.page = "home"
                window.refreshData()
            } else {
                window.page = "home"
            }
        }

        function onBookingsChanged() {
            window.refreshData()
        }
    }

    Component.onCompleted: {
        if (appController.loggedIn)
            refreshData()
    }

    FileDialog {
        id: jsonExportDialog
        title: "Сохранить резервную копию данных"
        fileMode: FileDialog.SaveFile
        nameFilters: ["JSON files (*.json)"]
        defaultSuffix: "json"

        onAccepted: {
            var path = decodeURIComponent(selectedFile.toString().replace(/^file:\/\//, ""))
            appController.exportDataToJson(path)
        }
    }

    Popup {
        id: calendarPopup
        width: 340
        height: 390
        modal: true
        anchors.centerIn: Overlay.overlay
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        background: Rectangle {
            color: "#242b40"
            radius: 12
            border.color: "#414960"
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 12

            RowLayout {
                Layout.fillWidth: true

                Button {
                    text: "<"
                    onClicked: window.changeMonth(-1)
                }

                Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    text: Qt.locale("ru_RU").monthName(
                              window.selectedMonth + 1,
                              Locale.LongFormat)
                          + " " + window.selectedYear
                    color: "white"
                    font.bold: true
                    font.pixelSize: 17
                }

                Button {
                    text: ">"
                    onClicked: window.changeMonth(1)
                }
            }

            DayOfWeekRow {
                locale: Qt.locale("ru_RU")
                Layout.fillWidth: true

                delegate: Label {
                    text: model.shortName
                    color: "#aab1c3"
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            MonthGrid {
                Layout.fillWidth: true
                Layout.fillHeight: true
                month: window.selectedMonth
                year: window.selectedYear
                locale: Qt.locale("ru_RU")

                delegate: Rectangle {
                    required property var model
                    radius: 6

                    color: model.date.toDateString() ===
                           window.selectedDate.toDateString()
                           ? "#596ee8" : "transparent"

                    Text {
                        anchors.centerIn: parent
                        text: model.day
                        color: model.month === window.selectedMonth
                               ? "white" : "#687187"
                    }

                    MouseArea {
                        anchors.fill: parent
                        enabled: model.month === window.selectedMonth &&
                                 model.date >= new Date(
                                     new Date().getFullYear(),
                                     new Date().getMonth(),
                                     new Date().getDate())

                        onClicked: {
                            window.selectedDate = model.date
                            calendarPopup.close()
                        }
                    }
                }
            }

            Button {
                Layout.fillWidth: true
                text: "Сегодня"
                onClicked: {
                    window.selectedDate = new Date()
                    window.selectedMonth = new Date().getMonth()
                    window.selectedYear = new Date().getFullYear()
                    calendarPopup.close()
                }
            }
        }
    }

    // Авторизация
    Rectangle {
        anchors.fill: parent
        color: "#171923"
        visible: !appController.loggedIn

        ColumnLayout {
            id: authColumn
            anchors.centerIn: parent
            width: 360
            spacing: 16

            property bool registerMode: false

            Label {
                text: "COMPUTER CLUB"
                color: "#8797ff"
                font.pixelSize: 17
                font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }

            Label {
                text: authColumn.registerMode
                      ? "Регистрация" : "Вход в систему"
                color: "white"
                font.pixelSize: 28
                font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }

            TextField {
                id: nameField
                visible: authColumn.registerMode
                Layout.fillWidth: true
                placeholderText: "Ваше имя"
            }

            TextField {
                id: emailField
                Layout.fillWidth: true
                placeholderText: "Электронная почта"
            }

            TextField {
                id: passwordField
                Layout.fillWidth: true
                placeholderText: "Пароль"
                echoMode: TextInput.Password
            }

            Button {
                Layout.fillWidth: true
                text: authColumn.registerMode
                      ? "Зарегистрироваться" : "Войти"

                onClicked: {
                    if (authColumn.registerMode) {
                        if (appController.registerUser(
                                    nameField.text,
                                    emailField.text,
                                    passwordField.text)) {
                            authColumn.registerMode = false
                            nameField.clear()
                            emailField.clear()
                            passwordField.clear()
                        }
                    } else {
                        appController.login(
                            emailField.text,
                            passwordField.text)
                    }
                }
            }

            Button {
                Layout.fillWidth: true
                flat: true
                text: authColumn.registerMode
                      ? "Уже есть аккаунт? Войти"
                      : "Нет аккаунта? Регистрация"

                onClicked: authColumn.registerMode =
                           !authColumn.registerMode
            }

            Label {
                Layout.fillWidth: true
                text: appController.statusMessage
                color: "#aab5ff"
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }

    // Основная часть приложения
    RowLayout {
        anchors.fill: parent
        spacing: 0
        visible: appController.loggedIn

        Rectangle {
            Layout.preferredWidth: 220
            Layout.fillHeight: true
            color: "#202536"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 18
                spacing: 12

                Label {
                    text: "COMPUTER\nCLUB"
                    color: "#8797ff"
                    font.pixelSize: 23
                    font.bold: true
                    Layout.bottomMargin: 24
                }

                Label {
                    text: appController.currentUserName
                    color: "white"
                    font.pixelSize: 16
                    font.bold: true
                }

                Label {
                    text: appController.isAdmin
                          ? "Администратор" : "Клиент"
                    color: "#929bb0"
                    font.pixelSize: 13
                    Layout.bottomMargin: 20
                }

                Repeater {
                    model: {
                        var items = [
                            { title: "Главная", value: "home" },
                            { title: "Бронирование", value: "booking" },
                            { title: "Мои бронирования", value: "bookings" },
                            { title: "История", value: "history" }
                        ]

                        if (appController.isAdmin) {
                            items.push({
                                title: "Заявки клиентов",
                                value: "adminBookings"
                            })
                            items.push({
                                title: "Компьютеры",
                                value: "adminComputers"
                            })
                            items.push({
                                title: "Тарифы",
                                value: "adminRates"
                            })
                            items.push({
                                title: "Игровые сессии",
                                value: "adminSessions"
                            })
                            items.push({
                                title: "Статистика",
                                value: "adminStats"
                            })
                        }

                        return items
                    }

                    delegate: Button {
                        Layout.fillWidth: true
                        text: modelData.title
                        flat: true

                        contentItem: Text {
                            text: parent.text
                            color: window.page === modelData.value
                                   ? "white" : "#aab1c3"
                            font.pixelSize: 14
                            horizontalAlignment: Text.AlignLeft
                            verticalAlignment: Text.AlignVCenter
                        }

                        background: Rectangle {
                            radius: 8
                            color: window.page === modelData.value
                                   ? "#4659a9" : "transparent"
                        }

                        onClicked: {
                            window.page = modelData.value
                            window.refreshData()
                        }
                    }
                }

                Item {
                    Layout.fillHeight: true
                }

                Button {
                    Layout.fillWidth: true
                    visible: appController.isAdmin
                    text: "Экспортировать JSON"
                    onClicked: jsonExportDialog.open()
                }

                Button {
                    Layout.fillWidth: true
                    text: "Выйти"
                    onClicked: appController.logout()
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#171923"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 32
                spacing: 20

                Label {
                    text: {
                        if (window.page === "home") return "Главная"
                        if (window.page === "booking") return "Бронирование"
                        if (window.page === "bookings") return "Мои бронирования"
                        if (window.page === "history") return "История посещений"
                        if (window.page === "adminBookings") return "Заявки клиентов"
                        if (window.page === "adminComputers") return "Управление компьютерами"
                        if (window.page === "adminRates") return "Управление тарифами"
                        if (window.page === "adminSessions") return "Управление игровыми сессиями"
                        if (window.page === "adminStats") return "Статистика клуба"
                        return "Главная"
                    }

                    color: "white"
                    font.pixelSize: 29
                    font.bold: true
                }

                // Главная
                ColumnLayout {
                    visible: window.page === "home"
                    Layout.fillWidth: true
                    spacing: 16

                    Label {
                        text: "Добро пожаловать, " +
                              appController.currentUserName + "!"
                        color: "#c5cbe0"
                        font.pixelSize: 20
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        implicitHeight: 130
                        radius: 12
                        color: "#242b40"

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 22

                            Label {
                                text: "Ваш компьютерный клуб"
                                color: "white"
                                font.pixelSize: 19
                                font.bold: true
                            }

                            Label {
                                text: "Здесь вы можете забронировать компьютер и следить за своими заявками."
                                color: "#aab1c3"
                                wrapMode: Text.WordWrap
                                Layout.fillWidth: true
                            }
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 14

                        Repeater {
                            model: [
                                { value: window.computers.length,
                                  title: "Компьютеров" },
                                { value: window.bookings.length,
                                  title: "Активных заявок" }
                            ]

                            delegate: Rectangle {
                                Layout.fillWidth: true
                                implicitHeight: 100
                                radius: 10
                                color: "#242b40"

                                ColumnLayout {
                                    anchors.centerIn: parent

                                    Label {
                                        text: modelData.value
                                        color: "white"
                                        font.pixelSize: 27
                                        font.bold: true
                                        Layout.alignment: Qt.AlignHCenter
                                    }

                                    Label {
                                        text: modelData.title
                                        color: "#aab1c3"
                                    }
                                }
                            }
                        }
                    }

                    Button {
                        text: "Забронировать компьютер"
                        onClicked: window.page = "booking"
                    }
                }

                // Бронирование
                ColumnLayout {
                    visible: window.page === "booking"
                    Layout.fillWidth: true
                    spacing: 14

                    Label {
                        text: "Выберите компьютер"
                        color: "white"
                    }

                    ComboBox {
                        id: computerBox
                        Layout.fillWidth: true
                        model: window.computers
                        textRole: "name"
                        valueRole: "id"
                        displayText: currentIndex >= 0
                                      ? currentText : "Компьютеры не найдены"
                    }

                    Label {
                        text: "Выберите тариф"
                        color: "white"
                    }

                    ComboBox {
                        id: rateBox
                        Layout.fillWidth: true
                        model: window.rates
                        textRole: "name"
                        valueRole: "id"
                        displayText: currentIndex >= 0
                                      ? currentText : "Тарифы не найдены"
                    }

                    Label {
                        text: "Дата посещения"
                        color: "white"
                    }

                    Button {
                        Layout.fillWidth: true
                        implicitHeight: 46
                        text: window.formatDate(window.selectedDate)
                        onClicked: calendarPopup.open()
                    }

                    Label {
                        text: "Время начала"
                        color: "white"
                    }

                    ComboBox {
                        id: timeBox
                        Layout.fillWidth: true
                        model: [
                            "09:00", "09:30", "10:00", "10:30",
                            "11:00", "11:30", "12:00", "12:30",
                            "13:00", "13:30", "14:00", "14:30",
                            "15:00", "15:30", "16:00", "16:30",
                            "17:00", "17:30", "18:00", "18:30",
                            "19:00", "19:30", "20:00", "20:30",
                            "21:00", "21:30", "22:00", "22:30"
                        ]
                        currentIndex: 12
                    }

                    Label {
                        text: "Длительность (часы)"
                        color: "white"
                    }

                    SpinBox {
                        id: durationBox
                        from: 1
                        to: 24
                        value: 2
                    }

                    Button {
                        Layout.fillWidth: true
                        text: "Отправить заявку"

                        onClicked: {
                            if (computerBox.currentIndex < 0 ||
                                rateBox.currentIndex < 0)
                                return

                            if (appController.createBooking(
                                    computerBox.currentValue,
                                    rateBox.currentValue,
                                    window.isoDateTime(),
                                    durationBox.value)) {
                                window.refreshData()
                                window.page = "bookings"
                            }
                        }
                    }
                }

                // Активные бронирования
                ColumnLayout {
                    visible: window.page === "bookings"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 10

                    RowLayout {
                        Layout.fillWidth: true

                        Label {
                            text: "Активные заявки"
                            color: "#aab1c3"
                        }

                        Item {
                            Layout.fillWidth: true
                        }

                        Button {
                            text: "Обновить"
                            onClicked: window.refreshData()
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 10
                        model: window.bookings

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 105
                            radius: 10
                            color: "#242b40"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 16

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 5

                                    Label {
                                        text: "Заявка №" + modelData.id
                                        color: "white"
                                        font.bold: true
                                    }

                                    Label {
                                        text: "Компьютер: " + modelData.computerId
                                        color: "#aab1c3"
                                    }

                                    Label {
                                        text: modelData.startTime +
                                              " · " + modelData.duration + " ч."
                                        color: "#aab1c3"
                                    }

                                    Label {
                                        text: modelData.status
                                        color: "#8797ff"
                                    }
                                }

                                Button {
                                    text: "Отменить"

                                    onClicked: {
                                        if (appController.cancelBooking(modelData.id))
                                            window.refreshData()
                                    }
                                }
                            }
                        }

                        Label {
                            anchors.centerIn: parent
                            visible: window.bookings.length === 0
                            text: "Активных бронирований пока нет"
                            color: "#929bb0"
                        }
                    }
                }

                // История
                ColumnLayout {
                    visible: window.page === "history"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 10

                    RowLayout {
                        Layout.fillWidth: true

                        Label {
                            text: "История заявок"
                            color: "#aab1c3"
                        }

                        Item {
                            Layout.fillWidth: true
                        }

                        Button {
                            text: "Обновить"
                            onClicked: window.refreshData()
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 10
                        model: window.history

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 105
                            radius: 10
                            color: "#242b40"

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 5

                                Label {
                                    text: "Заявка №" + modelData.id
                                    color: "white"
                                    font.bold: true
                                }

                                Label {
                                    text: "Компьютер: " + modelData.computerId
                                    color: "#aab1c3"
                                }

                                Label {
                                    text: modelData.startTime +
                                          " · " + modelData.duration + " ч."
                                    color: "#aab1c3"
                                }

                                Label {
                                    text: modelData.status
                                    color: "#8797ff"
                                }
                            }
                        }

                        Label {
                            anchors.centerIn: parent
                            visible: window.history.length === 0
                            text: "История пока пуста"
                            color: "#929bb0"
                        }
                    }
                }


                // Управление игровыми сессиями
                ColumnLayout {
                    visible: window.page === "adminSessions" && appController.isAdmin
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 14

                    Label {
                        text: "Запуск новой игровой сессии"
                        color: "#aab1c3"
                        font.pixelSize: 16
                    }

                    Label { text: "Клиент"; color: "white" }
                    ComboBox {
                        id: sessionClientBox
                        Layout.fillWidth: true
                        model: window.sessionClients
                        textRole: "name"
                        valueRole: "id"
                        displayText: currentIndex >= 0 ? currentText : "Клиенты не найдены"
                    }

                    Label { text: "Свободный компьютер"; color: "white" }
                    ComboBox {
                        id: sessionComputerBox
                        Layout.fillWidth: true
                        model: window.availableComputers
                        textRole: "name"
                        valueRole: "id"
                        displayText: currentIndex >= 0 ? currentText : "Нет свободных компьютеров"
                    }

                    Label { text: "Тариф"; color: "white" }
                    ComboBox {
                        id: sessionRateBox
                        Layout.fillWidth: true
                        model: window.rates
                        textRole: "name"
                        valueRole: "id"
                        displayText: currentIndex >= 0 ? currentText : "Тарифы не найдены"
                    }

                    Button {
                        Layout.fillWidth: true
                        text: "Начать игровую сессию"
                        enabled: sessionClientBox.currentIndex >= 0 &&
                                 sessionComputerBox.currentIndex >= 0 &&
                                 sessionRateBox.currentIndex >= 0
                        onClicked: {
                            if (appController.startSession(
                                    sessionClientBox.currentValue,
                                    sessionComputerBox.currentValue,
                                    sessionRateBox.currentValue)) {
                                window.refreshData()
                            }
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Label {
                            text: "Активные игровые сессии"
                            color: "#aab1c3"
                            font.pixelSize: 16
                        }
                        Item { Layout.fillWidth: true }
                        Button {
                            text: "Обновить"
                            onClicked: window.refreshData()
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 10
                        model: window.activeSessions

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 145
                            radius: 10
                            color: "#242b40"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 14
                                spacing: 12

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 5
                                    Label {
                                        text: "Сессия №" + modelData.id + " · " + modelData.userName
                                        color: "white"
                                        font.bold: true
                                    }
                                    Label {
                                        text: "Компьютер: " + modelData.computerName
                                        color: "#aab1c3"
                                    }
                                    Label {
                                        text: "Тариф: " + modelData.rateName
                                        color: "#aab1c3"
                                    }
                                    Label {
                                        text: "Начало: " + modelData.startTime
                                        color: "#aab1c3"
                                    }
                                }

                                Button {
                                    text: "Завершить сессию"
                                    onClicked: {
                                        if (appController.finishSession(modelData.id))
                                            window.refreshData()
                                    }
                                }
                            }
                        }

                        Label {
                            anchors.centerIn: parent
                            visible: window.activeSessions.length === 0
                            text: "Активных игровых сессий нет"
                            color: "#929bb0"
                        }
                    }
                }

                // Статистика клуба
                ScrollView {
                    visible: window.page === "adminStats" && appController.isAdmin
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true

                    ColumnLayout {
                        width: parent.width
                        spacing: 16

                        RowLayout {
                            Layout.fillWidth: true

                            Label {
                                text: "Сводные показатели"
                                color: "#aab1c3"
                                font.pixelSize: 16
                            }

                            Item { Layout.fillWidth: true }

                            Button {
                                text: "Обновить"
                                onClicked: window.refreshData()
                            }
                        }

                        GridLayout {
                            Layout.fillWidth: true
                            columns: 3
                            rowSpacing: 14
                            columnSpacing: 14

                            Repeater {
                                model: [
                                    { title: "Всего компьютеров", value: window.computers.length.toString() },
                                    { title: "Свободно", value: window.countComputersByStatus(0).toString() },
                                    { title: "Занято сейчас", value: window.countComputersByStatus(1).toString() },
                                    { title: "Текущая загрузка", value: window.calculateOccupancyPercent().toFixed(1) + "%" },
                                    { title: "Не работает", value: window.countComputersByStatus(2).toString() },
                                    { title: "Всего заявок", value: window.adminBookings.length.toString() },
                                    { title: "Ожидают подтверждения", value: window.countBookingsByStatus("Ожидает подтверждения").toString() },
                                    { title: "Подтверждено", value: window.countBookingsByStatus("Подтверждено").toString() },
                                    { title: "Завершено", value: window.countBookingsByStatus("Завершено").toString() },
                                    { title: "Отклонено", value: window.countBookingsByStatus("Отклонено").toString() },
                                    { title: "Всего игровых сессий", value: Number(window.sessionStats.totalSessions || 0).toString() }
                                ]

                                delegate: Rectangle {
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 105
                                    radius: 10
                                    color: "#242b40"

                                    Column {
                                        anchors.fill: parent
                                        anchors.margins: 14
                                        spacing: 8

                                        Label {
                                            width: parent.width
                                            text: modelData.title
                                            color: "#aab1c3"
                                            wrapMode: Text.WordWrap
                                            font.pixelSize: 13
                                        }

                                        Label {
                                            text: modelData.value
                                            color: "#8797ff"
                                            font.pixelSize: 27
                                            font.bold: true
                                        }
                                    }
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 110
                            radius: 10
                            color: "#242b40"

                            Column {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 8

                                Label {
                                    text: "Фактическая выручка по игровым сессиям"
                                    color: "#aab1c3"
                                    wrapMode: Text.WordWrap
                                }

                                Label {
                                    text: Number(window.sessionStats.totalRevenue || 0).toFixed(2) + " руб."
                                    color: "#8797ff"
                                    font.pixelSize: 27
                                    font.bold: true
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: Math.max(100, 54 + window.sessionStats.revenueByDay.length * 30)
                            radius: 10
                            color: "#242b40"

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 8

                                Label {
                                    text: "Выручка по дням"
                                    color: "white"
                                    font.bold: true
                                }

                                Repeater {
                                    model: window.sessionStats.revenueByDay || []
                                    delegate: RowLayout {
                                        Layout.fillWidth: true
                                        Label {
                                            Layout.fillWidth: true
                                            text: modelData.date
                                            color: "#aab1c3"
                                        }
                                        Label {
                                            text: Number(modelData.revenue).toFixed(2) + " руб."
                                            color: "#8797ff"
                                            font.bold: true
                                        }
                                    }
                                }

                                Label {
                                    visible: !window.sessionStats.revenueByDay || window.sessionStats.revenueByDay.length === 0
                                    text: "Данных о выручке пока нет"
                                    color: "#929bb0"
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: Math.max(100, 54 + window.sessionStats.computerOccupancy.length * 30)
                            radius: 10
                            color: "#242b40"

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 8

                                Label {
                                    text: "Количество сессий по компьютерам"
                                    color: "white"
                                    font.bold: true
                                }

                                Repeater {
                                    model: window.sessionStats.computerOccupancy || []
                                    delegate: RowLayout {
                                        Layout.fillWidth: true
                                        Label {
                                            Layout.fillWidth: true
                                            text: "Компьютер №" + modelData.computerId
                                            color: "#aab1c3"
                                        }
                                        Label {
                                            text: modelData.sessions + " сесс."
                                            color: "#8797ff"
                                            font.bold: true
                                        }
                                    }
                                }

                                Label {
                                    visible: !window.sessionStats.computerOccupancy || window.sessionStats.computerOccupancy.length === 0
                                    text: "Данных об использовании компьютеров пока нет"
                                    color: "#929bb0"
                                }
                            }
                        }

                        Label {
                            Layout.fillWidth: true
                            text: "Выручка рассчитывается по записям игровых сессий в базе данных, а не по стоимости заявок на бронирование. Показатели охватывают весь период с начала ведения базы данных."
                            color: "#929bb0"
                            wrapMode: Text.WordWrap
                            font.pixelSize: 12
                        }
                    }
                }

                // Управление компьютерами
                ColumnLayout {
                    visible: window.page === "adminComputers" && appController.isAdmin
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 12

                    Label {
                        text: editingComputerId === 0 ? "Добавить компьютер" : "Редактировать компьютер №" + editingComputerId
                        color: "#aab1c3"
                    }

                    TextField {
                        id: computerNameField
                        Layout.fillWidth: true
                        placeholderText: "Название компьютера, например PC-07"
                    }

                    TextField {
                        id: computerSpecsField
                        Layout.fillWidth: true
                        placeholderText: "Характеристики компьютера"
                    }

                    ComboBox {
                        id: computerStatusBox
                        Layout.fillWidth: true
                        model: ["Свободен", "Занят", "Не работает"]
                        currentIndex: 0
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Button {
                            text: editingComputerId === 0 ? "Добавить" : "Сохранить"
                            onClicked: {
                                var ok = editingComputerId === 0
                                    ? appController.addComputer(computerNameField.text, computerSpecsField.text, computerStatusBox.currentIndex)
                                    : appController.updateComputer(editingComputerId, computerNameField.text, computerSpecsField.text, computerStatusBox.currentIndex)
                                if (ok) {
                                    window.refreshData()
                                    window.clearComputerForm()
                                }
                            }
                        }
                        Button {
                            text: "Очистить"
                            onClicked: window.clearComputerForm()
                        }
                    }

                    Label {
                        text: "Список компьютеров"
                        color: "#aab1c3"
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 8
                        model: window.computers

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 105
                            radius: 10
                            color: "#242b40"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 12
                                spacing: 10

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 4
                                    Label { text: modelData.name; color: "white"; font.bold: true }
                                    Label { text: modelData.specifications; color: "#aab1c3"; wrapMode: Text.WordWrap; Layout.fillWidth: true }
                                    Label { text: window.computerStatusName(modelData.status); color: "#8797ff" }
                                }

                                ColumnLayout {
                                    Button {
                                        text: "Изменить"
                                        onClicked: {
                                            window.editingComputerId = modelData.id
                                            computerNameField.text = modelData.name
                                            computerSpecsField.text = modelData.specifications
                                            computerStatusBox.currentIndex = modelData.status
                                        }
                                    }
                                    Button {
                                        text: "Удалить"
                                        onClicked: {
                                            if (appController.removeComputer(modelData.id)) {
                                                window.refreshData()
                                                window.clearComputerForm()
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        Label {
                            anchors.centerIn: parent
                            visible: window.computers.length === 0
                            text: "Компьютеров пока нет"
                            color: "#929bb0"
                        }
                    }
                }

                // Управление тарифами
                ColumnLayout {
                    visible: window.page === "adminRates" && appController.isAdmin
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 12

                    Label {
                        text: editingRateId === 0 ? "Добавить тариф" : "Редактировать тариф №" + editingRateId
                        color: "#aab1c3"
                    }

                    TextField {
                        id: rateNameField
                        Layout.fillWidth: true
                        placeholderText: "Название тарифа"
                    }

                    TextField {
                        id: ratePriceField
                        Layout.fillWidth: true
                        placeholderText: "Стоимость за час, руб."
                        text: "100"
                        validator: DoubleValidator { bottom: 0.0; decimals: 2 }
                    }

                    TextField {
                        id: rateDescriptionField
                        Layout.fillWidth: true
                        placeholderText: "Описание тарифа"
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Button {
                            text: editingRateId === 0 ? "Добавить" : "Сохранить"
                            onClicked: {
                                var price = Number(ratePriceField.text)
                                if (ratePriceField.text.trim() === "" || isNaN(price))
                                    return
                                var ok = editingRateId === 0
                                    ? appController.addRate(rateNameField.text, price, rateDescriptionField.text)
                                    : appController.updateRate(editingRateId, rateNameField.text, price, rateDescriptionField.text)
                                if (ok) {
                                    window.refreshData()
                                    window.clearRateForm()
                                }
                            }
                        }
                        Button {
                            text: "Очистить"
                            onClicked: window.clearRateForm()
                        }
                    }

                    Label {
                        text: "Список тарифов"
                        color: "#aab1c3"
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 8
                        model: window.rates

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 105
                            radius: 10
                            color: "#242b40"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 12
                                spacing: 10

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 4
                                    Label { text: modelData.name; color: "white"; font.bold: true }
                                    Label { text: modelData.price + " руб./ч."; color: "#8797ff" }
                                    Label { text: modelData.description; color: "#aab1c3"; wrapMode: Text.WordWrap; Layout.fillWidth: true }
                                }

                                ColumnLayout {
                                    Button {
                                        text: "Изменить"
                                        onClicked: {
                                            window.editingRateId = modelData.id
                                            rateNameField.text = modelData.name
                                            ratePriceField.text = String(modelData.price)
                                            rateDescriptionField.text = modelData.description
                                        }
                                    }
                                    Button {
                                        text: "Удалить"
                                        onClicked: {
                                            if (appController.removeRate(modelData.id)) {
                                                window.refreshData()
                                                window.clearRateForm()
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        Label {
                            anchors.centerIn: parent
                            visible: window.rates.length === 0
                            text: "Тарифов пока нет"
                            color: "#929bb0"
                        }
                    }
                }

                // Административная панель
                ColumnLayout {
                    visible: window.page === "adminBookings" &&
                             appController.isAdmin
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 10

                    Label {
                        text: "Все заявки клиентов"
                        color: "#aab1c3"
                    }

                    TextField {
                        id: bookingSearchField
                        Layout.fillWidth: true
                        placeholderText: "Поиск по клиенту, email, дате или компьютеру"
                        text: window.bookingSearchText
                        onTextChanged: {
                            window.bookingSearchText = text
                            window.applyBookingSearch()
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        Label {
                            Layout.fillWidth: true
                            text: "Найдено заявок: " + window.filteredAdminBookings.length
                            color: "#929bb0"
                        }

                        Button {
                            text: "Сбросить"
                            onClicked: {
                                bookingSearchField.clear()
                                window.bookingSearchText = ""
                                window.applyBookingSearch()
                            }
                        }

                        Button {
                            text: "Обновить"
                            onClicked: window.refreshAdminBookings()
                        }
                    }

                    ListView {
                        id: adminBookingsView
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 10
                        model: window.filteredAdminBookings

                        delegate: Rectangle {
                            width: adminBookingsView.width
                            height: 170
                            radius: 10
                            color: "#242b40"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 15

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 5

                                    Label {
                                        text: "Заявка №" + modelData.id
                                        color: "white"
                                        font.bold: true
                                    }

                                    Label {
                                        text: "Клиент: " + modelData.userName
                                        color: "#aab1c3"
                                    }

                                    Label {
                                        text: "Email: " + modelData.email
                                        color: "#aab1c3"
                                    }

                                    Label {
                                        text: "Компьютер: " + modelData.computerName
                                        color: "#aab1c3"
                                    }

                                    Label {
                                        text: "Тариф: " + modelData.rateName +
                                              " (" + modelData.hourlyPrice + " руб./ч.)"
                                        color: "#aab1c3"
                                    }

                                    Label {
                                        text: modelData.startTime +
                                              " · " + modelData.duration + " ч."
                                        color: "#aab1c3"
                                    }

                                    Label {
                                        text: modelData.status
                                        color: "#8797ff"
                                    }
                                }

                                ColumnLayout {
                                    spacing: 8

                                    Button {
                                        text: "Подтвердить"
                                        enabled: modelData.status ===
                                                 "Ожидает подтверждения"

                                        onClicked: {
                                            if (appController.setBookingStatus(
                                                    modelData.id, 1)) {
                                                window.refreshAdminBookings()
                                            }
                                        }
                                    }

                                    Button {
                                        text: "Отклонить"
                                        enabled: modelData.status ===
                                                 "Ожидает подтверждения"

                                        onClicked: {
                                            if (appController.setBookingStatus(
                                                    modelData.id, 2)) {
                                                window.refreshAdminBookings()
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        Label {
                            anchors.centerIn: parent
                            visible: window.filteredAdminBookings.length === 0
                            text: window.adminBookings.length === 0
                                   ? "Заявок пока нет"
                                   : "По заданным условиям ничего не найдено"
                            color: "#929bb0"
                        }
                    }
                }

                Item {
                    Layout.fillHeight: true
                }

                Label {
                    text: appController.statusMessage
                    color: "#8797ff"
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                }
            }
        }
    }
}
