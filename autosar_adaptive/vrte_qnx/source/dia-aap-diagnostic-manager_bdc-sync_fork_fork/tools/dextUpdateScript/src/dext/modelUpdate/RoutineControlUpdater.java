// @copyright 2023 ETAS GmbH. All rights reserved.
package dext.modelUpdate;

import java.io.IOException;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;

import org.eclipse.core.commands.ExecutionException;
import org.eclipse.core.runtime.OperationCanceledException;
import org.eclipse.emf.common.util.EList;
import org.eclipse.emf.ecore.resource.Resource;
import org.eclipse.emf.transaction.TransactionalEditingDomain;
import org.eclipse.sphinx.emf.model.IModelDescriptor;
import org.eclipse.sphinx.emf.util.EObjectUtil;
import org.eclipse.sphinx.emf.util.WorkspaceTransactionUtil;

import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MAction;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MContext;

import autosar40.diagnosticextract.commondiagnostics.DiagnosticRequestRoutineResults;
import autosar40.diagnosticextract.commondiagnostics.DiagnosticRoutine;
import autosar40.diagnosticextract.commondiagnostics.DiagnosticStartRoutine;
import autosar40.diagnosticextract.commondiagnostics.DiagnosticStopRoutine;
import autosar40.diagnosticextract.dcm.DiagnosticAccessPermission;
import autosar40.diagnosticextract.dcm.diagnosticservice.routinecontrol.DiagnosticRoutineControl;

public class RoutineControlUpdater implements IJavaM2MAction {

	@Override
	public boolean runUpdate(IJavaM2MContext context) {

		 TransactionalEditingDomain editingdomain = context.getTransactionalEditingDomain();
		  try {
		      WorkspaceTransactionUtil.executeInWriteTransaction(editingdomain, new Runnable() {

		        @Override
		        public void run() {
		        	IModelDescriptor modelDescriptor = context.getModelDescriptor();
		        	List<DiagnosticRoutineControl> allRoutineControls = EObjectUtil.getAllInstancesOf(modelDescriptor, DiagnosticRoutineControl.class, true);
		        	for (DiagnosticRoutineControl rc:allRoutineControls) {
		        		DiagnosticAccessPermission accessPermission = rc.getAccessPermission();
		        		if (accessPermission!=null) {
							rc.setAccessPermission(null);
							context.getLogger().logInfo("AccessPermission removed from RoutineControl: "+rc.getShortName());
							DiagnosticRoutine routine = rc.getRoutine();
							if (routine!=null) {
								DiagnosticStartRoutine start = routine.getStart();
								if (start !=null ) {
									context.getLogger().logInfo("AccessPermission "+accessPermission.getShortName()+" set for Start Subroutine: "+start.getShortName());
									start.setAccessPermission(accessPermission);
								}

								DiagnosticStopRoutine stop = routine.getStop();
								if (stop!=null) {
									stop.setAccessPermission(accessPermission);
									context.getLogger().logInfo("AccessPermission "+accessPermission.getShortName()+" set for Stop Subroutine: "+stop.getShortName());
								}


								DiagnosticRequestRoutineResults requestResult = routine.getRequestResult();
								if (requestResult!=null) {
									requestResult.setAccessPermission(accessPermission);
									context.getLogger().logInfo("AccessPermission "+accessPermission.getShortName()+" set for RequestResult Subroutine: "+requestResult.getShortName());
								}

							}

						}
		        	}
		        }
		      }, null);
		    }
		    catch (OperationCanceledException | ExecutionException e) {
		      context.getLogger().logError(e.toString());
		      return false;
		    }

		  EList<Resource> resources = editingdomain.getResourceSet().getResources();
		  List<Resource> tempList=new ArrayList<>();
		  tempList.addAll(resources);
		  Iterator<Resource> iterator = tempList.iterator();
		 while(iterator.hasNext()) {
			  try {
				  iterator.next().save(new HashMap<>());
			} catch (IOException e) {
				  context.getLogger().logError(e.toString());
			}

		  }


		return true;
	}

}
