#include "ChannelSync.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/ChannelScanner.h"
#include "comm/LinkDiscoveryLogic.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/radio/RadioLinkMonitor.h"

// Every command sent from the discovery channel fails unless the car happens to be
// listening there, so those failures are kept out of the link-quality figures.
static void enterChannelPhase(LinkChannelPhase phase, uint8_t operationalChannel) {
    if (phase == LinkChannelPhase::Discovery) {
        setUndeliveredFrameCounting(false);
        initChannelBroadcast();
        return;
    }
    stopChannelBroadcast();
    applyWifiChannel(operationalChannel);
    setUndeliveredFrameCounting(true);
}

static void advertiseIfDue(unsigned long now, uint8_t operationalChannel) {
    static unsigned long lastAdvertisedMs = 0;
    if (now - lastAdvertisedMs < LINK_DISCOVERY_ADVERTISE_INTERVAL_MS) return;
    lastAdvertisedMs = now;
    sendChannelAdvertisement(operationalChannel);
}

// Both boards run the same two-phase fallback (comm/LinkDiscoveryLogic.h): alternate
// with the operational channel while the link has only just dropped, then camp on the
// discovery channel once it is clearly gone. Camping is what lets a receiver powered
// on long after the transmitter still find it — the transmitter is sitting on the
// rendezvous channel advertising, not cycling away from it.
void updateChannelReadvertise(unsigned long now, uint8_t operationalChannel, bool carHeard) {
    static unsigned long lastHeardMs = 0;
    static unsigned long phaseStartedMs = 0;
    static LinkChannelPhase phase = LinkChannelPhase::Operational;
    static bool searchLogged = false;

    if (lastHeardMs == 0 || carHeard) lastHeardMs = now;
    if (carHeard) searchLogged = false;

    const LinkChannelPhase wanted = getNextLinkChannelPhase(phase, now - lastHeardMs,
                                                            now - phaseStartedMs,
                                                            TRANSMITTER_DISCOVERY_WINDOWS);
    if (wanted != phase) {
        phase = wanted;
        phaseStartedMs = now;
        enterChannelPhase(phase, operationalChannel);
    }
    if (phase != LinkChannelPhase::Discovery) return;

    advertiseIfDue(now, operationalChannel);
    if (searchLogged) return;
    searchLogged = true;
    debugLogger.logf("[RESYNC] Car silent — advertising channel %d on channel %d", operationalChannel,
                     LINK_DISCOVERY_CHANNEL);
}
