#pragma once

#include <QObject>
#include <qqmlintegration.h>

// Small, dependency-free escape hatch for the Kestrel shell to return freed
// heap pages after large transient UI work (the application menu builds a
// ListModel of every desktop entry and decodes its icons).
class KestrelMemory : public QObject {
	Q_OBJECT
	QML_ELEMENT
	QML_SINGLETON

public:
	explicit KestrelMemory(QObject* parent = nullptr): QObject(parent) {}

	Q_INVOKABLE void trim();
};
