/**************************************************************************
 *
 * Copyright 2014 Canonical Ltd.
 * Copyright 2014 Carlos J Mazieri <carlos.mazieri@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation; version 3.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * File: locationsfactory.cpp
 * Date: 05/03/2014
 */

#include "locationsfactory.h"
#include "cleanurl.h"
#include "diriteminfo.h"
#include "disklocation.h"
#include "location.h"
#include "locationurl.h"
#include "trashiteminfo.h"
#include "trashlocation.h"

#include <QDebug>
#include <QDir>

LocationsFactory::LocationsFactory(QObject* parent)
    : QObject(parent)
    , m_curLoc(0)
    , m_lastValidFileInfo(0)
{
    addLocation(new DiskLocation(Location::LocalDisk));
    addLocation(new TrashLocation(Location::TrashDisk));
}

LocationsFactory::~LocationsFactory()
{
    ::qDeleteAll(m_locations);
    m_locations.clear();
    if (m_lastValidFileInfo) {
        delete m_lastValidFileInfo;
    }
}

/*!
 * \brief LocationsFactory::parse() identifies what main location that path/url refers to
 * \param path it is supposed to be always a full path like: file:///myDir /myDir trash:/// trash:///myDir
 * \return
 */

Location* LocationsFactory::parse(const QString& uPath)
{
    int index = -1;
    int type = -1;
    Location* location = 0;
    if ((index = uPath.indexOf(LocationUrl::UrlIndicator)) != -1) {
        int counter = m_locations.count();
        while (counter--) {
            m_tmpPath = m_locations.at(counter)->urlBelongsToLocation(uPath, index);
            if (!m_tmpPath.isEmpty()) {
                type = m_locations.at(counter)->type();
                break;
            }
        }
    } else {
        m_tmpPath = DirItemInfo::removeExtraSlashes(uPath, -1);
        type = Location::LocalDisk;
        if (!m_tmpPath.startsWith(QDir::rootPath()) && m_curLoc) {
            //it can be any, check current location
            type = m_curLoc->type();
        }
    }
    if (!m_tmpPath.isEmpty() && type != -1) {
        location = m_locations.at(type);
    }
#if DEBUG_MESSAGES
    qDebug() << Q_FUNC_INFO << "input path:" << uPath << "location:" << location << "type:" << type;
#endif
    return location;
}

Location* LocationsFactory::setNewPath(const QString& uPath)
{
    storeValidFileInfo(0);
    CleanUrl url(uPath);

    Location* location = parse(url.cleanUrl());
    if (location) {
        DirItemInfo* item = validateCurrentUrl(location);
        if (item) {
            //isContentReadable() must already carry execution permission
            if (item->isValid() && item->isBrowsable() && item->isContentReadable()) {
                location->setInfoItem(item);
                if (location != m_curLoc) {
                    if (m_curLoc) {
                        m_curLoc->stopWorking();
                    }
                    emit locationChanged(m_curLoc, location);
                    location->startWorking();
                    m_curLoc = location;
                }
            } else {
                storeValidFileInfo(item);
                location = 0;
            }
        } else {
            // not valid
            location = 0;
        }
    }
#if DEBUG_MESSAGES
    qDebug() << Q_FUNC_INFO << "input path:" << uPath << "location result:" << location;
#endif
    return location;
}

void LocationsFactory::storeValidFileInfo(DirItemInfo* item)
{
    if (m_lastValidFileInfo) {
        delete m_lastValidFileInfo;
    }
    m_lastValidFileInfo = item;
}

DirItemInfo* LocationsFactory::validateCurrentUrl(Location* location)
{
    DirItemInfo* item = location->validateUrlPath(m_tmpPath);

    //now just see if the item is readable
    if (item != 0 && !item->isContentReadable()) {
        delete item;
        item = 0;
    }
    return item;
}

void LocationsFactory::addLocation(Location* location)
{
    m_locations.append(location);
}
