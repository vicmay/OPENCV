# OpenCV Tcl ML Module

This document describes the Tcl commands available in the `::opencv::ml` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| svmCreate | Create an SVM handle | none | Returns handle name |
| svmTrainAuto | Train SVM automatically | <svm_handle> <samples_mat> <responses_mat> | Returns boolean |
| svmPredict | Predict with SVM | <svm_handle> <sample_mat> | Returns float |
| svmSetType | Set SVM type | <svm_handle> <type> | |
| svmSetKernel | Set SVM kernel | <svm_handle> <kernelType> | |
| svmSetC | Set SVM C parameter | <svm_handle> <C> | |
| svmSetGamma | Set SVM gamma parameter | <svm_handle> <gamma> | |
| svmSave | Save SVM to file | <svm_handle> <filename> | |
| svmLoad | Load SVM from file | <filename> | Returns handle name |
| kNearestCreate | Create a KNearest handle | none | Returns handle name |
| kNearestTrain | Train KNearest | <knn_handle> <samples_mat> <responses_mat> | Returns boolean |
| kNearestPredict | Predict with KNearest | <knn_handle> <sample_mat> | Returns float |
| rTreesCreate | Create an RTrees handle | none | Returns handle name |
| rTreesTrain | Train RTrees | <rtrees_handle> <samples_mat> <responses_mat> | Returns boolean |
| rTreesPredict | Predict with RTrees | <rtrees_handle> <sample_mat> | Returns float |
| annMLPCreate | Create an ANN_MLP handle | none | Returns handle name |
| annMLPTrain | Train ANN_MLP | <annmlp_handle> <samples_mat> <responses_mat> | Returns boolean |
| annMLPPredict | Predict with ANN_MLP | <annmlp_handle> <sample_mat> | Returns float |

## Usage Examples

```tcl
# Create and train an SVM
set svm [::opencv::ml::svmCreate]
::opencv::ml::svmTrainAuto $svm $samples $responses

# Predict with SVM
set result [::opencv::ml::svmPredict $svm $sample]
```

See the test script `tests/test_opencv_ml.tcl` for more usage patterns and error handling examples. 