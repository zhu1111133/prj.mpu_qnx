// *************************************************************************
// *                                                                       *
// *                      ROBERT BOSCH GMBH                                *
// *                          STUTTGART                                    *
// *                                                                       *
// *          Alle Rechte vorbehalten - All rights reserved                *
// *                                                                       *
// *************************************************************************

#ifndef DVR_MANAGER_H
#define DVR_MANAGER_H

#include <string>

namespace bosch {
namespace dvr {

/**
 * @brief DVR Manager class for managing Digital Video Recording functionality
 */
class DVRManager {
public:
    DVRManager();
    ~DVRManager();

    /**
     * @brief Initialize the DVR Manager
     * @return true if initialization successful, false otherwise
     */
    bool initialize();

    /**
     * @brief Start DVR recording
     * @return true if started successfully, false otherwise
     */
    bool startRecording();

    /**
     * @brief Stop DVR recording
     * @return true if stopped successfully, false otherwise
     */
    bool stopRecording();

    /**
     * @brief Check if DVR is currently recording
     * @return true if recording, false otherwise
     */
    bool isRecording() const;

private:
    bool m_isInitialized;
    bool m_isRecording;
};

} // namespace dvr
} // namespace bosch

#endif // DVR_MANAGER_H
