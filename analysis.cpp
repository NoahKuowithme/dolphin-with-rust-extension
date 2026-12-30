#include "analysis.h"
#include <QCryptographicHash>
#include <QFileInfo>
#include <QDir>
#include <QDateTime>
#include <QMap>
#include <QSet>
#include <QHash>
#include <QFile>
#include <sys/stat.h>
#include <filesystem>

namespace fs = std::filesystem;

static quint32 letterPair(const QString &name, int i)
{
    return (quint32(name.at(i).unicode()) << 16) | name.at(i + 1).unicode();
}

QList<int> Report::matching(const QString &query) const
{
    const auto needle = query.toCaseFolded();
    QList<int> matches;
    if (needle.size() < 2) {
        for (int i = 0; i < rows.size(); ++i)
            if (rows[i].other.contains(needle))
                matches << i;
    } else {
        const auto candidates = pairs.value(letterPair(needle, 0));
        for (int i : candidates)
            if (rows[i].other.contains(needle))
                matches << i;
    }
    return matches;
}

static QString digest(const QString &path, const Stop &stop)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    QCryptographicHash hash(QCryptographicHash::Sha256);
    while (!*stop) {
        auto block = f.read(1024 * 1024);
        if (f.error() != QFile::NoError)
            return {};
        if (block.isEmpty())
            return QString::fromLatin1(hash.result().toHex());
        hash.addData(block);
    }
    return {};
}

static QString difference(const QFileInfo &a, const QFileInfo &b, const Stop &stop)
{
    if (a.isSymLink() || b.isSymLink())
        return a.isSymLink() && b.isSymLink() && a.readSymLink() == b.readSymLink()
            ? QString() : "連結不同";
    if (a.isDir() && b.isDir())
        return {};
    if (!a.isFile() || !b.isFile())
        return "類型不同";
    if (a.size() != b.size())
        return "大小不同";
    const auto delta = a.lastModified().toMSecsSinceEpoch() - b.lastModified().toMSecsSinceEpoch();
    if (qAbs(delta) > 2000)
        return delta > 0 ? "目前欄較新" : "另一欄較新";
    auto first = digest(a.filePath(), stop);
    auto second = digest(b.filePath(), stop);
    if (first.isEmpty() || second.isEmpty())
        return "無法讀取";
    return first == second ? QString() : "內容不同";
}

Report analyze(Task task, const QStringList &roots, const Stop &stop)
{
    Report report;
    QMap<QString, QFileInfo> sides[2];
    QMap<QString, qint64> totals;
    QMap<qint64, QStringList> sizes;
    QSet<QPair<quint64, quint64>> seen;
    auto visit = [&](const QFileInfo &f, int side, const QDir &base) {
        auto path = f.absoluteFilePath();
        auto relative = base.relativeFilePath(path);
        if (task == Task::Compare) {
            sides[side].insert(relative, f);
        } else if (task == Task::Search) {
            const auto name = f.fileName().toCaseFolded();
            const int row = report.rows.size();
            for (int i = 0; i + 1 < name.size(); ++i) {
                auto &hits = report.pairs[letterPair(name, i)];
                if (hits.isEmpty() || hits.last() != row)
                    hits << row;
            }
            report.rows.append({path, f.isDir() ? "資料夾" : "檔案", name, f.isDir() ? 0 : f.size()});
        } else if (task == Task::Usage) {
            if (!f.isSymLink())
                totals[base.filePath(relative.section('/', 0, 0))] += f.isFile() ? f.size() : 0;
        } else if (f.isFile() && !f.isSymLink()) {
            struct stat st;
            if (::stat(QFile::encodeName(path), &st) != 0) {
                ++report.unreadable;
                return;
            }
            const QPair<quint64, quint64> identity(st.st_dev, st.st_ino);
            if (seen.contains(identity))
                return;
            seen.insert(identity);
            sizes[f.size()].append(path);
        }
    };
    for (int i = 0; i < roots.size() && !*stop; ++i) {
        const QString root = roots.at(i);
        QFileInfo fi(root);
        if (task == Task::Checksums) {
            if (!fi.isFile() || fi.isSymLink()) {
                ++report.unreadable;
                continue;
            }
            auto hash = digest(root, stop);
            if (hash.isEmpty())
                ++report.unreadable;
            else
                report.rows.append({root, hash, {}, fi.size()});
            continue;
        }
        if (!fi.isDir()) {
            if (task == Task::Duplicates && fi.isFile())
                visit(fi, i, fi.dir());
            else
                ++report.unreadable;
            continue;
        }
        QDir base(root);
        std::error_code ec;
        fs::recursive_directory_iterator it(fs::path(QFile::encodeName(root).constData()), ec), end;
        if (ec)
            ++report.unreadable;
        while (it != end && !*stop) {
            const auto path = QFile::decodeName(it->path().c_str());
            if (!QFileInfo(path).isReadable() && QFileInfo(path).isDir()) {
                ++report.unreadable;
                it.disable_recursion_pending();
            }
            visit(QFileInfo(path), i, base);
            it.increment(ec);
            if (ec)
                ++report.unreadable;
        }
    }
    if (*stop)
        return {};
    if (task == Task::Compare) {
        for (const auto &[name, f] : std::as_const(sides[0]).asKeyValueRange()) {
            if (*stop)
                return {};
            const auto peer = sides[1].take(name);
            const QString status = peer.filePath().isEmpty() ? "只有目前欄" : difference(f, peer, stop);
            if (!status.isEmpty())
                report.rows.append({f.filePath(), status, peer.filePath(), f.isFile() ? f.size() : 0});
        }
        for (const auto &f : std::as_const(sides[1]))
            report.rows.append({{}, "只有另一欄", f.filePath(), f.isFile() ? f.size() : 0});
    } else if (task == Task::Usage) {
        for (const auto &[path, size] : std::as_const(totals).asKeyValueRange())
            report.rows.append({path, QFileInfo(path).isDir() ? "資料夾" : "檔案", {}, size});
    } else if (task == Task::Duplicates) {
        int number = 0;
        for (const auto &[size, paths] : std::as_const(sizes).asKeyValueRange()) {
            if (paths.size() < 2)
                continue;
            QMap<QString, QStringList> groups;
            for (const auto &path : paths) {
                if (*stop)
                    return {};
                auto hash = digest(path, stop);
                if (hash.isEmpty())
                    ++report.unreadable;
                else
                    groups[hash] << path;
            }
            for (const auto &group : std::as_const(groups)) {
                if (group.size() < 2)
                    continue;
                ++number;
                for (const auto &path : group)
                    report.rows.append({path, QString("第 %1 組（%2 份）").arg(number).arg(group.size()), {}, size});
            }
        }
    }
    if (task == Task::Usage || task == Task::Duplicates)
        std::stable_sort(report.rows.begin(), report.rows.end(),
                         [](const Row &a, const Row &b) { return a.size > b.size; });
    return report;
}
