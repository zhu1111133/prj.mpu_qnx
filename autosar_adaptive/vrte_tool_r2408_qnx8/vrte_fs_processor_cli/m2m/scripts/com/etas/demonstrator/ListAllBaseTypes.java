/*
 * Copyright (c) ETAS GmbH 2024, all rights reserved.
 */
package com.etas.demonstrator;

import java.util.Collection;
import java.util.List;

import org.eclipse.emf.ecore.resource.Resource;
import org.eclipse.sphinx.emf.util.EObjectUtil;

import com.bosch.vrte.diag.m2m.interfacing.impl.ContextLogger;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MAction;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MContext;

import autosar40.commonstructure.basetypes.SwBaseType;

/**
 * Java Class contains the necessary logic to read (list all base data types) the data from model.
 */
public class ListAllBaseTypes implements IJavaM2MAction {

  @Override
  public boolean runUpdate(final IJavaM2MContext context) {

    // retrieve all the loaded AUTOSAR resources inside the current project
    Collection<Resource> projectResources = context.getModelDescriptor().getLoadedResources(false);

    // fetch all SwBaseTypes
    List<SwBaseType> allSwBaseTypes = EObjectUtil.getAllInstancesOf(projectResources, SwBaseType.class, true);

    // log the SwBaseTypes' short names
    ContextLogger logger = context.getLogger();
    for (SwBaseType baseType : allSwBaseTypes) {
      logger.logInfo(baseType.getShortName());
    }

    return true;
  }
}
