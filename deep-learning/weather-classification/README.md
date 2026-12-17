# Weather Image Classification

Classifies photos into 11 weather types, such as rain, snow, hail, lightning and rainbow. The notebook compares two CNNs built from scratch with a ResNet50 pretrained on ImageNet. Explanations in the notebook are in Greek.

## Results

Accuracy on 686 test images:

| Model | Test accuracy |
|---|---|
| Simple CNN | 63.1% |
| Deeper CNN with batch normalisation and dropout | 63.7% |
| ResNet50, fine-tuned | **78.9%** |

The dataset has 6,860 images, resized to 224×224 and split 80/10/10 into training, validation and test sets.

## Running it

The notebook was written for Kaggle with a GPU. Attach the weather dataset so it is available at `/kaggle/input/weather-dataset/dataset`, or change `dataset_path`.

**Libraries:** TensorFlow/Keras, PyTorch/torchvision, scikit-learn, OpenCV, NumPy, pandas, Matplotlib, seaborn
