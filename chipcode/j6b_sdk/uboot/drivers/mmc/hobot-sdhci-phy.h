#ifndef HOBOT_SDHCI_PHY_H_
#define HOBOT_SDHCI_PHY_H_

struct sdhci_hobot_phy {
	void __iomem *hrs_addr;
	struct mmc *mmc;
};

int sdhci_hobot_phy_execute_training(struct sdhci_hobot_phy *phy);
int do_hbmmc_training_mode(struct sdhci_hobot_phy *phy, u32 mode);
int do_hbmmc_phy_set_mode_delay(struct sdhci_hobot_phy *phy, u32 mode, u32 delay);
#endif  // HOBOT_SDHCI_PHY_H_
