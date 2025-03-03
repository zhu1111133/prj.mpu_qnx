/*
 * Copyright (c) ETAS GmbH 2024, all rights reserved.
 */
package com.etas.demonstrator;

import java.util.SortedMap;

import com.bosch.vrte.diag.m2m.utils.InstanceSpecifierGenerator;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MAction;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MContext;

import org.eclipse.emf.ecore.EObject;

public class ModelUpdateInstanceSpecifier implements IJavaM2MAction{

  // Filtering the resulting instance specifiers from instanceSpecifierDump list using RegEx
  // If no filter needed set ""
  // This filter only applies for shortName of EObjects
  // if you want to search case-insensitiv use "(?i).*"+ YOUR ENTRY + ".*",
  // e.g. if you want to search for the shortName "pport" use following RegEx: "(?i).*pport.*"
  private static final String FILTER = "";
  
  // set true if you want additional information on instance specifier in console output
  private static final boolean IS_LOG = false;
  
  // set true if you want to generate .txt files containing the InstanceSpecifiers in the "_out" directory
  private static final boolean GENERATE_OUTPUT_TXT = false;


  /**
   * Model Update functionality's entry point
   */
  @Override
  public boolean runUpdate(IJavaM2MContext arg0) {

    // create an instance of the InstanceSpecifiedGenerator
    InstanceSpecifierGenerator isg = new InstanceSpecifierGenerator(FILTER, IS_LOG, GENERATE_OUTPUT_TXT, arg0);

    // generate the instance specifiers, results could be read from the returned map
    SortedMap<String, EObject> resultMap = isg.generateInstanceSpecifier();

    // return true, if instance specifiers were generated
    return !resultMap.isEmpty();
  }
}
