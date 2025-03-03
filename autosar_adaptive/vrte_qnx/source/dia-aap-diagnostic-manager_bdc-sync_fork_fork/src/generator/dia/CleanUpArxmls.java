// @copyright 2024 ETAS GmbH. All rights reserved.

// Clean up formatting of the ARXML files
//
// Run with
// $VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b . -fp '**.arxml' modelupdate -j src/generator/dia/CleanUpArxmls.java

package generator.dia;

import org.eclipse.sphinx.emf.util.WorkspaceTransactionUtil;

import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MAction;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MContext;

public class CleanUpArxmls implements IJavaM2MAction {
	/**
	 * Just saves all files in the project.
	 */
	@Override
	public boolean runUpdate(final IJavaM2MContext context) {
		var arModelUtil = context.getARModelUtil();
		var logger = context.getLogger();
		var editingDomain = context.getTransactionalEditingDomain();

		try {
			WorkspaceTransactionUtil.executeInWriteTransaction(editingDomain, new Runnable() {

				@Override
				public void run() {
					logger.logInfo("Cleaning up formatting of ARXML files");
				}
			}, "Cleaning up formatting of ARXML files");
		} catch (Exception e) {
			logger.logError(e.toString());
			return false;
		}

		arModelUtil.save();

		return true;
	}

}
