#pragma once

class QString;
class QWidget;

namespace CalculatorUI
{
    enum class InstanceStatus { Listening, Forwarded, Unavailable };

    InstanceStatus setupSingleInstance(QWidget& window, const QString& runtimeDirectory);
}
